#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o /tmp/dp1135r4 dp1135.c
nice -n 10 /tmp/dp1135r4 20000 a076227_ext.txt
gcc -O2 -o /tmp/modcheck1135 modcheck.c -lm
python3 verify.py
nice -n 10 python3 compare_mod.py
sha256sum a076227_ext.txt
echo "ALL CHECKS PASS"
