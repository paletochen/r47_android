#!/usr/bin/env python3
"""exitlink.py <without|with> <rounds> : EXIT as the serial request press "@k 32", over the full link

The simulator TSERprobe with serve takes the place of the calculator and a second simulator sends the requests with --remote. "without" sets NOCLEAR, the
behaviour before the fix. Each round sends EXIT at a different moment and takes R07 twice, one second apart. Equal and above 0: stopped. Round 0 sends no EXIT
and is the control. Run it outside a sandbox, one at a time: two simulators with serve use the same TCP port.
"""
import os
import re
import subprocess
import sys
import threading
import time

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../.."))
T47 = os.path.abspath("build.sim.debug/TSERprobe/r47/t47")
ROUNDS = int(sys.argv[2])
ENV = dict(os.environ, EXITAT="never")
if sys.argv[1] == "without":
    ENV["NOCLEAR"] = "1"

server = subprocess.Popen([T47, "--reset", "-e", "flag S.CON 1; flag T47 1; readp build.sim.debug/putk/PUTK.p47; clstk; serve 120"],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=ENV)
port = None
for line in server.stdout:
    found = re.search(rb"pseudo-terminal (/dev/\S+?),", line)
    if found:
        port = found.group(1).decode()
        break
threading.Thread(target=server.stdout.read, daemon=True).start()


def run(script):
    out = subprocess.run([T47, "--remote", port, "-e", script], capture_output=True, timeout=30)
    found = re.findall(rb"GOT (-?\d+)", out.stdout + out.stderr)
    return int(found[-1]) if found else None


stopped = 0
try:
    time.sleep(1)
    for n in range(ROUNDS + 1):
        run("reg 07 -1; xeq PEX")
        time.sleep(0.2 + 0.0137 * n)
        if n > 0:
            run('press "@k 32"')
        a = run('puts "GOT [reg 07]"')
        time.sleep(1)
        b = run('puts "GOT [reg 07]"')
        ok = a is not None and a == b and a > 0
        print("%s %s: %s, %s: %s" % (sys.argv[1], "no EXIT" if n == 0 else "EXIT %d" % n, a, b, "stopped" if ok else "runs"), flush=True)
        if n > 0:
            stopped += ok
    print("%s: %d of %d stopped" % (sys.argv[1], stopped, ROUNDS))
finally:
    server.kill()
