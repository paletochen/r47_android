"""replay.py <record> : replays the record of trace416.py against a copy of the free list.
As recorded: every address and region count must equal the record (control). Then with long integers of 2 blocks, the size on the calculator."""
import collections
import sys

rec = []
for line in open(sys.argv[1]):
    w = line.split()
    if len(w) >= 10:
        rec.append((w[0], int(w[1]), max(int(w[2]), 1), int(w[4]), w[7], line.strip()))


def replay(longsize, control):
    free = [[rec[0][1], 200000]]
    live = {}
    most = 0
    first = None
    bad = 0
    sizes = collections.Counter()

    def release(at, n):
        free.append([at, n])
        free.sort()
        m = []
        for r in free:
            if m and m[-1][0] + m[-1][1] == r[0]:
                m[-1][1] += r[1]
            else:
                m.append(r)
        free[:] = m

    for k, (op, addr, size, regions, f, line) in enumerate(rec):
        ok = True
        if op in "AM":
            n = longsize if size == 3 and f == "reallocateRegister" else size
            sizes[n] += 1
            best = None
            for r in free:
                if r[1] == n:
                    best = r
                    break
                if r[1] > n and (best is None or r[1] < best[1]):
                    best = r
            at = best[0]
            best[0] += n
            best[1] -= n
            if best[1] == 0:
                free.remove(best)
            live.setdefault(addr, []).append((at, n))
            ok = at == addr
        elif op == "R":
            at, n = live[addr].pop()
            live[addr].append((at, size))
            release(at + size, n - size)
        else:
            if not live.get(addr):
                ok = False
            else:
                release(*live[addr].pop(0))
        if op == "A":
            ok = ok and len(free) == regions
        if control and not ok:
            bad += 1
            first = first or (k + 1, line)
        most = max(most, len(free))
    return most, bad, first, sorted(sizes.items())


print("events", len(rec), "subroutine levels", sum(1 for r in rec if r[0] == "A" and r[4] == "fnExecute"))
print("as recorded: most free regions %d, differences from the record %d, first %s, sizes %s" % replay(3, True))
print("long integers of 2 blocks: most free regions %d, %d, %s, sizes %s" % replay(2, False))
