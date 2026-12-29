#!/usr/bin/env python3
"""rehearse42n.py : dm42n.py with a C47 simulator in the place of the DM42n. Run it outside a sandbox.

The simulator is TSERprobe of ../../SCON/2026-12-28/build.sh. With EXITAT set, serve processes one key event per cycle, as the main cycle of the calculator does.
NOCLEAR=1 in the environment gives the serial EXIT without its fix, the control.
"""
import os
import re
import subprocess
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(os.path.join(HERE, "../../../.."))
T47 = os.path.abspath("build.sim.debug/TSERprobe/t47")
server = subprocess.Popen([T47, "--reset", "-e", "flag S.CON 1; flag T47 1; clstk; serve 400"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          env=dict(os.environ, EXITAT="never"))
port = None
for line in server.stdout:
    found = re.search(rb"pseudo-terminal (/dev/\S+?),", line)
    if found:
        port = found.group(1).decode()
        break
threading.Thread(target=server.stdout.read, daemon=True).start()
try:
    print("exit", subprocess.run([sys.executable, HERE + "/dm42n.py", port], env=dict(os.environ, T47=T47)).returncode, flush=True)
finally:
    print("simulator", "running" if server.poll() is None else "ended with %d" % server.returncode, flush=True)
    server.kill()
