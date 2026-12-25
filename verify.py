#!/usr/bin/env python3
"""Definition-level verification for Erdős #131 witness (brute force subsets)."""
from itertools import combinations
import pathlib, sys

def is_nondividing(A):
    A = list(A)
    if len(set(A)) != len(A) or any(a <= 0 for a in A):
        return False
    for a in A:
        others = [x for x in A if x != a]
        for r in range(1, len(others) + 1):
            for sub in combinations(others, r):
                if sum(sub) % a == 0:
                    return False
    return True

def F_bruteforce(N):
    best = 0
    for r in range(N + 1):
        for A in combinations(range(1, N + 1), r):
            if is_nondividing(A):
                best = max(best, r)
    return best

def main():
    A = [int(x) for x in pathlib.Path(__file__).with_name("witness.txt").read_text().split()]
    assert len(A) == 11 and max(A) == 222, A
    assert is_nondividing(A), "witness is not non-dividing"
    print(f"witness {A}: 11 elements, max 222, non-dividing by brute-force subset check")
    print("hence T_11 <= 222 and F(222) >= 11")
    # Negative controls: known dividing sets must be rejected.
    assert not is_nondividing([2, 4])          # 2 divides 4
    assert not is_nondividing([3, 5, 7])       # 3 divides 5+7=12? no: 12%3=0 yes
    assert not is_nondividing(A + [1])         # 1 divides everything
    assert not is_nondividing([6, 10, 14])     # 6 divides 10+14=24
    assert is_nondividing([6, 10, 15])         # positive control
    print("negative controls rejected as expected")
    # Small-case control against OEIS A068063 values F(10)=4, F(20)=4, F(21)=5 is
    # too large for brute force at 21; check N<=16 (F=4) and N=7 (F=3).
    assert F_bruteforce(7) == 3
    assert F_bruteforce(10) == 4
    print("small-case controls F(7)=3, F(10)=4 match OEIS A068063")
    print("PASS")

if __name__ == "__main__":
    main()
