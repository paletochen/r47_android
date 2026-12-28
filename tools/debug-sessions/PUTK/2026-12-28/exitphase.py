"""exitphase.py <pgemu arguments> : pgemu that presses EXIT, PHASE code blocks after the 20th call of fnPutKey, and releases it HOLD blocks later

PHASE and HOLD come from the environment. PHASE=-1 presses nothing and prints the block count at the calls 20 to 24. At call 60 the run ends: EXIT did not stop
the program.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../pgemu"))
import pgemu
from unicorn import UC_HOOK_BLOCK

PHASE = int(os.environ["PHASE"])
HOLD = int(os.environ.get("HOLD", "0"))
calls = 0
blocks = 0
original = pgemu.Emulator._on_watched
original_init = pgemu.Emulator.__init__


def init(self, *args, **kwargs):
    original_init(self, *args, **kwargs)

    def on_block(uc, address, size, user_data):
        global blocks
        if calls < 20:
            return
        if blocks == PHASE:
            self._push_raw(33)
            print("PRESS at call", calls, flush=True)
        if PHASE >= 0 and blocks == PHASE + HOLD:
            self._push_raw(0)
            print("RELEASE at call", calls, flush=True)
        blocks += 1

    self.uc.hook_add(UC_HOOK_BLOCK, on_block)


def watched(self, uc, address, size, what):
    global calls
    original(self, uc, address, size, what)
    if what["name"] != "fnPutKey":
        return
    calls += 1
    if PHASE < 0 and 20 <= calls <= 24:
        print("BLOCKS", calls, blocks, flush=True)
    if calls == (24 if PHASE < 0 else 60):
        self.stop("call limit")


pgemu.Emulator.__init__ = init
pgemu.Emulator._on_watched = watched
sys.exit(pgemu.main())
