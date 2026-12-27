# Erdős #1135 ($500, Collatz) — exact surviving-residue counts to n=20000

**Outcome: finite PARTIAL result only.** Exact values a(n) for
0 ≤ n ≤ 20000 in `a076227_ext.txt.gz` (gzip of `a076227_ext.txt`,
SHA-256 of the uncompressed table
`27afba8fc50546a0773bcaeff11f43589617ee8a1ebd73368a69a0909c474389`;
a(20000) has 5714 digits), where a(n) is OEIS A076227: the
number of surviving Collatz residues mod 2^n, equivalently the number
of binary words v(1)..v(n) such that 3^(v(1)+...+v(m)) > 2^m for every
prefix length m ≤ n, with a(0)=1 (OEIS A076227 comment, Hikawa,
Jul 2026). By Terras (1976), via the OEIS A076227 comment (Cochin,
Sep 2026), the stopping-time distribution function satisfies
F(k) = a(k-1)/2^(k-1) for k ≥ 2, so the table gives exact F(k) for
k ≤ 20001. This does **not** solve the Collatz conjecture and is
**not** a prize claim, although #1135 carries a $500 figure (which
erdosproblems.com notes Erdős himself apparently never offered).

Author: David Balsa <davidbp87@gmail.com>. Consent: yes, David
authorised the work, publication and submission. Produced with AI
assistance: Muse (Meta), model Muse Spark 1.3, with adversarial
self-review. David did not personally check the mathematics.
No peer review.

## Novelty / prior work (checked 2026-12-27, before computing)

- OEIS A076227 (internal page read 2026-12-27): b-file by Hikawa and
  Nakanishi, "Table of n, a(n) for n = 0..3508"; Links checked,
  including Hikawa's Python rolling-layer DP program and Terras 1976.
  No terms beyond n=3508 there.
- Author's same-day earlier package (2026-12-27, repo
  davidbp87-droid/erdos-1135-surviving-residues, commit f06b7e09)
  gave a(n) to n=10000. This package strictly extends it: terms
  n=10001..20000 are new relative to both that table and the OEIS
  b-file. The first 10001 values agree with that table (checked
  during development; see verification below for in-package checks).
- EPAD Dec-2026 #1135 submission (VERIFIED 2026-12-24) is a different
  counting theorem (stopping-time counts robust under o(log n)
  threshold errors); it does not tabulate A076227.
- Zenodo/DataCite Dec-2026 Collatz items located 2026-12-27 give no
  A076227 terms beyond 3508 (e.g. a 1 Dec 2026 Terras sieve to k≤28).
  This is a dated negative search, not a priority proof.
- Prior work declared: Terras 1976 (admissible/active words, modified
  binomial recursion, F(k) identity); OEIS A076227 and its b-file to
  3508 (Hikawa–Nakanishi); Barina's verification below 2^71 (2025) is
  unrelated finite verification, not used here.

## Method

DP over (length m, ones j): dp_m[j] = dp_{m-1}[j] + dp_{m-1}[j-1] for
j ≥ jmin[m], else 0, where jmin[m] is the least j with 3^j > 2^m.
`dp1135.c` decides every jmin exactly (2^m and 3^j maintained as
base-10^18 big integers, multiply-by-small and compare; no floats),
updates the row in place descending in j (valid because dp[j-1] is
still the old row when dp[j] is updated), and maintains the total by
the recurrence a(m) = 2a(m-1) if jmin[m]=jmin[m-1], else
a(m) = 2a(m-1) − dp_{m-1}[jmin[m-1]]. Proof of the recurrence:
a(m) = Σ_{j≥jmin[m]} (dp_{m-1}[j]+dp_{m-1}[j-1]); the second sum is
a(m-1) (terms with j−1 < jmin[m-1] vanish); the first sum is a(m-1)
if jmin is unchanged, and a(m-1) − dp_{m-1}[jmin[m-1]] if jmin
increased by 1 (jmin never jumps more: 3^{jmin[m-1]+1} =
3·3^{jmin[m-1]} > 3·2^{m-1} > 2^m). Output checkpointed (flushed)
every 500 rows; run with `nice -n 10`.

## Verification (adversarial, second implementation, negative controls)

- `verify.py` (independent Python implementation): exact DP by
  explicit row sums — not the total recurrence — agreeing with the
  table for n=0..5000; brute-force word enumeration n≤16; OEIS terms
  a(0..39) and a(100); full-table structural checks for every
  m≤20000: a(m−1) ≤ a(m) ≤ 2a(m−1), with a(m)=2a(m−1) iff
  jmin[m]=jmin[m−1] (jmin recomputed exactly in Python) and strict
  inequality otherwise; negative controls (perturbed value,
  shifted-threshold count) rejected.
- `modcheck.c` + `compare_mod.py` (second implementation, full
  range): DP modulo 1,000,000,007, 998,244,353 and 2^64 with explicit
  row sums, agreeing with the exact table at every m≤20000.
  (Its jmin uses long-double logarithms with a margin assertion;
  exact jmin for all m is certified by `verify.py` and by the C DP's
  exact comparisons.)
- Clean-copy `./run.sh` regenerates the table and reruns all checks;
  SHA256SUMS included.

## Reproduce

    ./run.sh

(regenerates `a076227_ext.txt`, nice -n 10, then all checks; a few
minutes on one core). To inspect the shipped table without
regenerating: `gzip -dc a076227_ext.txt.gz > a076227_ext.txt`.

## Limitations

Finite table only; no progress on the Collatz conjecture itself, no
prize claim. Novelty is a dated search result only. The word
characterisation and Terras F(k) identity are cited inputs; the
computation itself depends on neither. Reviewer limitation
(2026-12-27, Erdős Problem a Day submission f7vab8,
https://erdosproblemaday.com/submission/f7vab8, verdict VERIFIED):
this table extends the author's earlier table to n=10000, and a
still longer table would not tell us anything new about the Collatz
problem itself. The values in the table are unchanged by this note.
