"""holes.py : writes holes.txt. HOLE stores a string in R00 to R98 and in .00 to .98, then 7 in every second one. HOLC is the control, 7 in every one of R00 to R98.
HOLR stores the string in R00, .00, R01, .01 and so on in a subroutine: its RTN releases 99 local registers between registers that stay.
HOLA does the same with 62 local registers, then takes 3 characters of R00: X = ABC is correct."""
S = "'ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGH'"
regs = ["%02d" % i for i in range(99)] + [".%02d" % i for i in range(99)]
out = ["LBL 'NOMV'", "  1 +", "  RTN"]
out += ["LBL 'HOLE'", "  LocR 99", "  " + S]
out += ["  STO " + r for r in regs]
out += ["  7"]
out += ["  STO " + r for r in regs[::2]]
out += ["  RTN"]
out += ["LBL 'HOLC'", "  LocR 99", "  " + S]
out += ["  STO " + r for r in regs[:99]]
out += ["  7"]
out += ["  STO " + r for r in regs[:99]]
out += ["  RTN"]
out += ["LBL 'HOLR'", "  XEQ 'HOLS'", "  RTN"]
out += ["LBL 'HOLS'", "  LocR 99", "  " + S]
for i in range(99):
    out += ["  STO %02d" % i, "  STO .%02d" % i]
out += ["  RTN"]
out += ["LBL 'HOLA'", "  1 2 + " + S, "  XEQ 'HOLB'", "  𝑥⇄𝑦", "  αLEFT 00", "  RTN"]
out += ["LBL 'HOLB'", "  LocR 62"]
for i in range(62):
    out += ["  STO %02d" % i, "  STO .%02d" % i]
out += ["  RTN"]
open("build.sim.debug/416/holes.txt", "w", encoding="utf-8").write("\n".join(out) + "\n")
