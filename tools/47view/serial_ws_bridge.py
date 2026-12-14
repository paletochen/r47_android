#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors
"""serial_ws_bridge.py: connects the USB serial port of a calculator to a WebSocket, so that 47view.html can control a real calculator on macOS.

47view.html connects to a real calculator over Web Serial, which only Chromium browsers have (Chrome, Edge, Opera, Brave). Safari does not
have it, so on a Mac with only Safari the USB calculator button does nothing. This bridge opens the serial port and serves the same byte stream on a
WebSocket. 47view.html then connects to it with the Simulator button, which uses a WebSocket and works in every browser, and controls the real
calculator. The bytes are passed on unchanged, so for the page the bridge looks the same as the simulator.

It needs only Python 3 and its standard library, no pyserial and no Tk, so it runs on the default macOS Python, where 47view.py does not.

    python3 serial_ws_bridge.py                         # finds the port by the macOS name /dev/cu.usbmodem*, serves ws://localhost:4048
    python3 serial_ws_bridge.py /dev/cu.usbmodemXXXX     # or a given serial device
    python3 serial_ws_bridge.py --ws 4049               # another WebSocket port
    python3 serial_ws_bridge.py /dev/ttyACM0            # Linux device name

On the calculator, switch S.CON on and set S.MOD to 3. Then open 47view.html from a file or from localhost, click Simulator, and keep the
address ws://localhost:4048 when the bridge uses the default port. One browser can connect at a time. The bridge keeps running, so reloading the page
connects again.
"""

import base64
import fcntl
import glob
import hashlib
import os
import select
import socket
import struct
import sys
import termios

WS_GUID = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"   # RFC 6455, section 1.3


def findPort(argv):                                # The device given on the command line, or else the first macOS usbmodem device
  for arg in argv:
    if not arg.startswith("-"):
      return arg
  ports = sorted(glob.glob("/dev/cu.usbmodem*")) or sorted(glob.glob("/dev/ttyACM*"))
  if not ports:
    sys.exit("No serial port found: plug the cable in with S.CON on, or name the device as the first argument.")
  return ports[0]


def wsPort(argv):                                  # The WebSocket port given after --ws, or else 4048, the default of 47view.html
  for i, arg in enumerate(argv):
    if arg == "--ws" and i + 1 < len(argv):
      return int(argv[i + 1])
  return 4048


def openSerial(path):                              # Opens the serial device raw and non-blocking, so the byte stream is passed on unchanged
  fd = os.open(path, os.O_RDWR | os.O_NONBLOCK | os.O_NOCTTY)
  try:
    mode = termios.tcgetattr(fd)
    mode[0] = mode[1] = mode[3] = 0                # iflag, oflag, lflag: no input, output or line processing
    mode[2] = (mode[2] & ~(termios.CSIZE | termios.PARENB)) | termios.CS8 | termios.CREAD | termios.CLOCAL
    mode[6][termios.VMIN] = 0
    mode[6][termios.VTIME] = 0
    termios.tcsetattr(fd, termios.TCSANOW, mode)
  except termios.error:
    pass                                           # Not a terminal, for example a simulator socket or a pipe used in a test: no settings are changed
  try:
    fcntl.ioctl(fd, termios.TIOCMBIS, struct.pack("I", termios.TIOCM_DTR | termios.TIOCM_RTS))  # Sets DTR and RTS, as pyserial does, so the calculator starts sending
  except (OSError, AttributeError):
    pass                                           # The device has no modem-control lines
  return fd


def handshake(client):                             # Reads the opening request and answers 101 with the computed accept key; returns False when it is not a WebSocket request
  request = b""
  while b"\r\n\r\n" not in request:
    chunk = client.recv(4096)
    if not chunk:
      return False
    request += chunk
    if len(request) > 65536:
      return False
  key = None
  for line in request.split(b"\r\n"):
    if line.lower().startswith(b"sec-websocket-key:"):
      key = line.split(b":", 1)[1].strip()
  if key is None:
    client.sendall(b"HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n")
    return False
  accept = base64.b64encode(hashlib.sha1(key + WS_GUID.encode()).digest())
  client.sendall(b"HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + accept + b"\r\n\r\n")
  return True


def frame(payload):                                # Builds one binary frame from server to client; these frames are never masked
  length = len(payload)
  if length < 126:
    header = struct.pack("!BB", 0x82, length)
  elif length < 65536:
    header = struct.pack("!BBH", 0x82, 126, length)
  else:
    header = struct.pack("!BBQ", 0x82, 127, length)
  return header + payload


def takeFrames(buffer):                            # Decodes and unmasks the complete frames at the start of buffer; returns (payloads, closed, rest), closed being True after a close frame
  payloads = []
  closed = False
  while len(buffer) >= 2:
    opcode = buffer[0] & 0x0F
    masked = buffer[1] & 0x80
    length = buffer[1] & 0x7F
    offset = 2
    if length == 126:
      if len(buffer) < 4:
        break
      length = struct.unpack("!H", buffer[2:4])[0]
      offset = 4
    elif length == 127:
      if len(buffer) < 10:
        break
      length = struct.unpack("!Q", buffer[2:10])[0]
      offset = 10
    if masked:
      if len(buffer) < offset + 4:
        break
      mask = buffer[offset:offset + 4]
      offset += 4
    if len(buffer) < offset + length:
      break
    data = bytearray(buffer[offset:offset + length])
    if masked:
      for i in range(length):
        data[i] ^= mask[i & 3]
    buffer = buffer[offset + length:]
    if opcode == 0x8:
      closed = True
      break
    if opcode <= 0x2:
      payloads.append(bytes(data))                 # Continuation, text or binary frame: its bytes go to the serial port
  return payloads, closed, buffer


def writeSerial(fd, data):                         # Writes every byte, waiting for room when the port is not ready
  while data:
    try:
      sent = os.write(fd, data)
      data = data[sent:]
    except BlockingIOError:
      select.select([], [fd], [], 1.0)


def pump(serialFd, client):                        # Passes bytes in both directions until the connection is lost
  buffer = b""
  while True:
    readable, _, _ = select.select([serialFd, client], [], [])
    if serialFd in readable:
      try:
        chunk = os.read(serialFd, 4096)
      except BlockingIOError:
        chunk = b""
      except OSError as error:
        print("serial_ws_bridge: serial read error, is the cable in and S.CON on? %s" % error, flush=True)
        return
      if chunk:
        client.sendall(frame(chunk))
    if client in readable:
      chunk = client.recv(4096)
      if not chunk:
        return
      buffer += chunk
      payloads, closed, buffer = takeFrames(buffer)
      for payload in payloads:
        writeSerial(serialFd, payload)
      if closed:
        return


def main():
  argv = sys.argv[1:]
  path = findPort(argv)
  port = wsPort(argv)
  serialFd = openSerial(path)
  listeners = []
  for family, addr in ((socket.AF_INET6, "::1"), (socket.AF_INET, "127.0.0.1")):  # localhost is ::1 on macOS and 127.0.0.1 elsewhere, so both addresses are used
    try:
      sock = socket.socket(family, socket.SOCK_STREAM)
      sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
      sock.bind((addr, port))
      sock.listen(1)
      listeners.append(sock)
    except OSError:
      pass                                         # This address family is not available on this computer
  if not listeners:
    sys.exit("Cannot listen on port %d: another program has it." % port)
  print("serial_ws_bridge: %s on ws://localhost:%d (::1 and 127.0.0.1), open 47view.html and click Simulator" % (path, port), flush=True)
  while True:
    ready, _, _ = select.select(listeners, [], [])
    client, _ = ready[0].accept()
    client.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
    try:
      if handshake(client):
        print("serial_ws_bridge: a browser connected", flush=True)
        pump(serialFd, client)
        print("serial_ws_bridge: the browser disconnected", flush=True)
    except (ConnectionError, OSError):
      pass
    finally:
      client.close()


if __name__ == "__main__":
  main()
