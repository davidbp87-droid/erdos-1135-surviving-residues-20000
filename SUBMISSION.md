Erdős #1135 ($500 prize problem, Collatz) — finite partial result,
not a complete solution and not prize-eligible.

Exact OEIS A076227 surviving-residue counts a(n) for n=0..20000,
extending the OEIS b-file (ends n=3508, checked 2026-12-27 incl.
Links) and the author's same-day table to n=10000
(erdos-1135-surviving-residues f06b7e09); new terms n=10001..20000.
a(n) counts binary words length n with 3^(ones in every prefix) >
2^(prefix length); Terras F(k)=a(k-1)/2^(k-1) for k>=2, so exact
F(k) for k<=20001. C DP exact base-10^18 integers, exact thresholds,
total recurrence proved in README; independent Python DP (row sums)
to n=5000, brute force n<=16, OEIS a(0..39)/a(100), full-table
structural doubling/boundary checks, three-modulus second
implementation full range, negative controls, clean-copy run.

Limitation (reviewer verdict 2026-12-27, submission f7vab8,
https://erdosproblemaday.com/submission/f7vab8, VERIFIED): the
table extends the author's earlier table to n=10000; a still longer
table would not tell us anything new about the Collatz problem
itself. Values unchanged.

Signed David Balsa <davidbp87@gmail.com>, consent yes.
AI disclosure: Muse (Meta) Spark 1.3. David authorised the work and
did not personally check the mathematics. No peer review.
