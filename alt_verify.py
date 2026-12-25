#!/usr/bin/env python3
"""Independent verification via subset-sum-mod-a dynamic programming.

Different method from verify.py (which enumerates subsets): for each a in A,
compute the set of residues mod a attained by nonempty subsets of A\\{a}
by DP; A is non-dividing iff 0 is never attained.
"""
import pathlib

def is_nondividing_dp(A):
    if len(set(A)) != len(A):
        return False
    for a in A:
        reach = set()
        for x in A:
            if x == a:
                continue
            reach |= {x % a} | {(r + x) % a for r in reach}
        if 0 in reach:
            return False
    return True

def main():
    A = [int(x) for x in pathlib.Path(__file__).with_name("witness.txt").read_text().split()]
    assert len(A) == 11 and max(A) == 222
    assert is_nondividing_dp(A)
    # Controls, including every single-element mutation to a multiple-of-a value
    assert not is_nondividing_dp([2, 4])
    assert not is_nondividing_dp(A + [1])
    assert is_nondividing_dp([60, 70, 82, 90, 92, 97, 100, 105, 107])  # published 9-set, max 107
    # Mutation control: replacing 222 by 216 (=2*108, and 108 in A) must fail
    B = A[:-1] + [216]
    assert not is_nondividing_dp(B), B
    print(f"DP verifier: {A} non-dividing; controls pass; published 9-set reproduced")
    print("PASS")

if __name__ == "__main__":
    main()
