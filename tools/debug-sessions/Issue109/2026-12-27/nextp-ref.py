"""Independent reference: distance from 10^n to the next prime, 40 round Miller-Rabin in Python integers."""
import random


def mr(n, rounds=40):
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for _ in range(rounds):
        x = pow(random.randrange(2, n - 1), d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


for e in (275, 299, 308, 318):
    k = 1
    while not mr(10**e + k):
        k += 2
    print("10^%d + %d" % (e, k))
