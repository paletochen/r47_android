#!/usr/bin/env python3
"""dm42n.py [port] : waits for a DM42n with C47_TSEREXIT.pg5, S.CON and T47, then runs the PUTK and the serial EXIT tests on it over --remote

Part 1: six PUTK cases. Part 2: EXIT as a key press during PEX, 12 moments. Part 3: EXIT as the serial request press "@k 32" during PEX, 12 moments.
In parts 2 and 3 R07 is taken twice, two seconds apart. Equal and above 0: stopped. Round 0 sends no EXIT and is the control: the count has to continue.
The client compares model, version and item count, so another calculator on USB is not accepted. The results are printed and written to
build.sim.debug/dm42n.log, or to build.sim.debug/rehearse42n.log when a port is given. PARTS=3 in the environment runs part 3 alone.
It stops at the first case after which the calculator gives no answer. Run it outside a sandbox.
"""
import glob
import os
import re
import subprocess
import sys
import time

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../.."))
T47 = os.environ.get("T47", os.path.abspath("build.sim.debug/TSEREXIT/t47"))   # rehearse42n.py sets another client
PROGRAM = "build.sim.debug/putk/PUTK.p47"
WAIT = 5400                                     # seconds to wait for the calculator
ROUNDS = 12
PARTS = os.environ.get("PARTS", "123")
log = open("build.sim.debug/" + ("rehearse42n.log" if sys.argv[1:] else "dm42n.log"), "w")
port = None
wrong = 0


def show(text):
    line = time.strftime("%H:%M:%S ") + text
    print(line, flush=True)
    log.write(line + "\n")
    log.flush()


def client(script):
    try:
        out = subprocess.run([T47, "--remote", port, "-e", script], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=30).stdout
    except subprocess.TimeoutExpired:
        return ""
    return out.decode("utf-8", "replace")


def get(script):
    found = re.findall(r"^GOT (.*)$", client(script), re.M)
    return found[-1].strip() if found else None


def lost(name):
    show("STOPPED at %s: no answer. Note the text on the screen before a key is pressed." % name)
    sys.exit(1)


def connect():
    global port
    end = time.time() + WAIT
    last = ""
    while time.time() < end:
        for p in sys.argv[1:] or sorted(glob.glob("/dev/cu.usbmodem*") + glob.glob("/dev/ttyACM*")):
            port = p
            out = client('puts "GOT ready"')
            if re.search(r"^GOT ready", out, re.M):
                show(re.search(r"Remote: .*", out).group(0))
                return
            reason = re.findall(r".*(?:no answer|another build|not set|cannot open).*", out)
            if reason and reason[-1] != last:
                last = reason[-1]
                show(last)
        time.sleep(3)
    show("NOT READY: no DM42n with TSEREXIT in %d seconds" % WAIT)
    sys.exit(2)


def check(name, correct, start, reading, limit=90):
    """Takes one reading a second. With requests in quick succession the calculator does not process the key that PUTK left in the key buffer."""
    global wrong
    client("clstk; reg 07 -1; " + start)
    begin = time.time()
    missing = 0
    value = None
    while time.time() - begin < limit and missing < 3:
        time.sleep(1)
        value = get(reading)
        if value == correct:
            show("ok    %s: %s, after %.0f s" % (name, value, time.time() - begin))
            return
        missing = missing + 1 if value is None else 0
    if missing == 3:
        lost(name)
    show("WRONG %s: correct is %s, measured %s" % (name, correct, value))
    wrong += 1


def exit_key():
    fd = os.open(port, os.O_RDWR | os.O_NOCTTY)
    os.write(fd, b"\x10KP21\n")                 # DMCP key 33, EXIT
    time.sleep(0.08)
    os.write(fd, b"\x10KR\n")
    time.sleep(0.05)
    os.close(fd)
    time.sleep(0.5)


def exit_request():
    client('press "@k 32"')


def exits(name, send):
    global wrong
    stopped = 0
    for n in range(ROUNDS + 1):
        client("reg 07 -1; xeq PEX")
        time.sleep(0.5 + 0.137 * n)
        if n > 0:
            send()
        a = get('puts "GOT [reg 07]"')
        time.sleep(2)
        b = get('puts "GOT [reg 07]"')
        if a is None and b is None:
            lost("%s, round %d" % (name, n))
        valid = all(v is not None and re.fullmatch(r"\d+", v) and int(v) > 0 for v in (a, b))
        if n == 0:
            runs = valid and int(b) < int(a)
            show("%s %s, no EXIT: R07 %s, %s: %s" % ("ok   " if runs else "WRONG", name, a, b, "continues" if runs else "does not count"))
            wrong += not runs
        else:
            ok = valid and a == b
            show("%s %s, EXIT %d: R07 %s, %s: %s" % ("ok   " if ok else "WRONG", name, n, a, b, "stopped" if ok else "not stopped"))
            stopped += ok
    show("%s: %d of %d stopped" % (name, stopped, ROUNDS))
    wrong += ROUNDS - stopped


show("waiting for the DM42n")
connect()
if get('puts "GOT [flag USER]"') != "0":
    show("NOT READY: USER is set, clear it")
    sys.exit(2)
if get('if {[catch {gto PDC}]} {puts "GOT none"} else {puts "GOT there"}') != "there":
    client("readp " + PROGRAM)
X = 'puts "GOT [reg X]"'
if "1" in PARTS:
    check("digit 7", "7", "xeq PDG", "press ENTER; " + X)
    check("softkey F1", "3", "menu STK; xeq PFN", X)
    check("down arrow", "11", "xeq PDC", X)
    check("R/S, started by XEQ", "4711", "xeq PRS", X)
    check("R/S, started by key", "4711", "gto PRS; press R/S", X)
    check("300 times R/S", "0 4711", "xeq PLP", 'puts "GOT [reg X] [reg Y]"')
if "2" in PARTS:
    exits("EXIT key", exit_key)
if "3" in PARTS:
    exits("serial EXIT", exit_request)
show("ALL OK" if wrong == 0 else "%d WRONG" % wrong)
sys.exit(1 if wrong else 0)
