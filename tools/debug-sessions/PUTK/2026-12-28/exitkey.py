#!/usr/bin/env python3
"""exitkey.py <version> <rounds> : EXIT as a key press on the R47, during PEX

The key goes to channel 0 of the serial console, which puts it in the key buffer of DMCP. That is the route of a pressed key. Each round presses at a different
moment and takes R07 twice, two seconds apart. Equal and above 0: stopped. Round 0 presses nothing and is the control.
"""
import glob
import os
import re
import subprocess
import sys
import time

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../.."))
T47 = os.path.abspath("build.sim.debug/%s/r47/t47" % sys.argv[1])
ROUNDS = int(sys.argv[2])
PORTS = sorted(glob.glob("/dev/cu.usbmodem*") + glob.glob("/dev/ttyACM*"))
if not PORTS:
    sys.exit("no calculator on USB")


def run(script):
    out = subprocess.run([T47, "--remote", PORTS[0], "-e", script], capture_output=True, timeout=30)
    found = re.findall(rb"GOT (-?\d+)", out.stdout + out.stderr)
    return int(found[-1]) if found else None


def exit_key():
    port = os.open(PORTS[0], os.O_RDWR | os.O_NOCTTY)
    os.write(port, b"\x10KP21\n")               # DMCP key 33, EXIT
    time.sleep(0.08)
    os.write(port, b"\x10KR\n")
    time.sleep(0.05)
    os.close(port)
    time.sleep(0.5)


if run('puts "GOT 1"') != 1:
    sys.exit("no answer from an R47 with %s, S.CON and T47" % sys.argv[1])
run("readp build.sim.debug/putk/PUTK.p47")
stopped = 0
for n in range(ROUNDS + 1):
    run("reg 07 -1; xeq PEX")
    time.sleep(0.5 + 0.137 * n)
    if n > 0:
        exit_key()
    a = run('puts "GOT [reg 07]"')
    time.sleep(2)
    b = run('puts "GOT [reg 07]"')
    ok = a is not None and a == b and a > 0
    print("%s: %s, %s: %s" % ("no EXIT" if n == 0 else "EXIT %d" % n, a, b, "stopped" if ok else "runs"), flush=True)
    if n > 0:
        stopped += ok
print("%d of %d stopped" % (stopped, ROUNDS))
