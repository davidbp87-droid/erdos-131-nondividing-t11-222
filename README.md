# Erdős Problem #131 — an 11-element non-dividing set with maximum 222

> **Correction / citation update (2026-12-26).** Citation correction (submission nnww7c): the lower bound 156 should cite OEIS A068063, whose b-file goes to n=155. Any novelty wording for that lower bound is withdrawn; credit the OEIS b-file as the prior source. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Finite partial result only.** This does not determine the growth order of
F(N), does not solve Erdős #131, and is not prize-eligible (no prize found).

## Problem

Let F(N) be the maximum size of A ⊆ {1,…,N} such that no a ∈ A divides the
sum of any nonempty subset of A∖{a} ("non-dividing"). Estimate F(N); in
particular is F(N) > N^{1/2−o(1)}? (erdosproblems.com/131)

Known: F(N) ≫ N^{1/5} (Csaba, via Erdős/ELRSS99); F(N) ≤ N^{1/4+o(1)}
(Pham–Zakharov, Geom. Funct. Anal. 2025, via non-averaging sets), so the
displayed question is answered no; the growth order between N^{1/5} and
N^{1/4+o(1)} remains open in the refereed literature. An unreviewed claim
F(N) = N^{1/5+o(1)} was submitted to erdosproblems.com on 24 July 2026
(erdosproblems.ai records it as pending/unexamined); we do not rely on it.

## Result

The set

    A = {108, 126, 162, 167, 173, 180, 186, 203, 209, 221, 222}

is non-dividing. Hence, with T_k the least N with F(N) ≥ k,

    T_11 ≤ 222,   F(222) ≥ 11.

## Prior finite values and novelty check (2026-12-25)

- OEIS A068063 (checked 2026-12-25, page and table): F(N) tabulated, first
  reaching 8 at N=65; Prove2Me records the b-file as ending at F(100)=8.
- Erdős Frontier Atlas (techno-optimist/erdos-frontier-atlas, checked
  2026-12-25): exhaustive T_9=107, T_10=155, and T_11 ∈ [156, 250] with a
  constructive 11-element witness of maximum 250. Our witness improves the
  upper end of that bracket from 250 to 222, i.e. T_11 ∈ [156, 222] if the
  Atlas lower bound is accepted; the witness itself is unconditional.
- Searches on 2026-12-25 found **no** Erdős Problem a Day submission or
  working report on #131 and **no** December 2026 Zenodo/DataCite deposit
  on #131 (queries: site:erdosproblemaday.com "Submission on Erdős #131";
  site:zenodo.org "Erdos Problem 131" / "Erdős Problem 131"; Zenodo/DataCite
  "non-dividing" F(N)). Absence in search is not proof of absence.
- **Honest scope:** #131 is *not* untouched by anyone — OEIS, the Atlas
  thresholds, Prove2Me formalisations and the pending growth claim above
  all touch it. It only satisfies the literal criteria (no EPAD
  submission/report and no Dec-2026 Zenodo deposit found) as of the dated
  searches. A screening of #1–200 on 2026-12-25 found no viable problem
  untouched by everyone.

## Method

Randomised greedy + local search (`search.c`, run with `nice -n 10`):
biased greedy construction of a non-dividing set in [60, M], then
remove-and-refill swaps. The witness was found at M=228, seed 111
(restart 511; see `search.log`). Earlier runs found maxima 247 (M=249,
seed 31337) and 229 (M=240, seed 777). No exhaustive lower-bound search
was attempted; T_11 exact value is not claimed.

## Verification

    ./run.sh

runs two independent verifiers: `verify.py` (brute-force subset
enumeration, negative controls, small cases F(7)=3, F(10)=4 vs OEIS) and
`alt_verify.py` (subset-sum-mod-a DP, mutation control, reproduction of
the published 9-element witness of maximum 107). See `ADVERSARIAL.md`.
