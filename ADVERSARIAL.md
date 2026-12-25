# Adversarial review — #131

Self-audit by the producing agent (no independent human referee; David
did not personally check the mathematics).

- Second implementation: `alt_verify.py` uses subset-sum-mod-a DP,
  algorithmically independent of `verify.py`'s subset enumeration.
  Both accept the witness.
- Negative controls: {2,4}, {3,5,7}, {6,10,14}, witness ∪ {1}, and the
  mutation 222→216 (=2·108 with 108 ∈ A) are all rejected; positive
  control {6,10,15} and the published 9-set (max 107) are accepted.
- Small cases: brute-force F(7)=3, F(10)=4 match OEIS A068063.
- Claim audit: only T_11 ≤ 222 / F(222) ≥ 11 is claimed from the
  witness. The bracket [156,222] additionally uses the Atlas lower
  bound T_11 ≥ 156 (from T_10=155), cited, not re-verified here.
  No exact T_11, no growth-order claim, no prize claim.
- Novelty audit: dated searches 2026-12-25 (see README); the problem
  is touched by others and only meets the literal EPAD/Zenodo criteria
  as far as those searches found.
- Clean-copy test: see `clean_copy.log`.
