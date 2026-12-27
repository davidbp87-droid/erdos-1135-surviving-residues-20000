#!/usr/bin/env python3
"""Compare exact table against modcheck.c output (3 moduli, full range)."""
import subprocess, sys
sys.set_int_max_str_digits(100000)
P1,P2=1000000007,998244353
vals={}
for ln in open("a076227_ext.txt"):
    k,v=ln.split(); vals[int(k)]=int(v)
N=max(vals)
out=subprocess.run(["/tmp/modcheck1135",str(N)],capture_output=True,text=True,check=True)
seen=0
for ln in out.stdout.splitlines():
    m,r1,r2,r3=map(int,ln.split())
    assert vals[m]%P1==r1 and vals[m]%P2==r2 and vals[m]%(1<<64)==r3, m
    seen+=1
assert seen==N+1
print(f"modcheck (1e9+7, 998244353, 2^64) agrees all m<= {N}")
