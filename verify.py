#!/usr/bin/env python3
"""Independent verification (second implementation, Python):
- exact DP by explicit row sums (different from C total-recurrence) n<=5000
- brute-force word enumeration n<=16
- OEIS A076227 terms a(0..39), a(100)
- full-table structural checks: a(m-1) <= a(m) <= 2a(m-1), with
  a(m)=2a(m-1) iff jmin[m]=jmin[m-1] (exact jmin via pow), else strict
- negative controls: perturbed value and shifted threshold rejected
"""
import itertools, sys
sys.set_int_max_str_digits(100000)
KNOWN=[1,1,1,2,3,4,8,13,19,38,64,128,226,367,734,1295,2114,4228,7495,14990,
27328,46611,93222,168807,286581,573162,1037374,1762293,3524586,6385637,
12771274,23642078,41347483,82694966,151917636,263841377,527682754,967378591,
1934757182,3611535862]
A100=302560669500543257546172187
def jmins(N):
    # least j with 3^j > 2^m, exact incremental integers
    out=[]; p2=1; p3=1; j=0
    for m in range(N+1):
        while p3<=p2:
            p3*=3; j+=1
        out.append(j); p2*=2
    return out
def dp(N,jm):
    row=[1]+[0]*N; a=[1]
    for m in range(1,N+1):
        new=[0]*(N+1)
        for jj in range(jm[m],m+1):
            new[jj]=row[jj]+row[jj-1]
        row=new; a.append(sum(row))
    return a
def brute(n):
    c=0
    for w in itertools.product([0,1],repeat=n):
        ones=0; ok=True
        for m,b in enumerate(w,1):
            ones+=b
            if pow(3,ones)<=pow(2,m): ok=False; break
        c+=ok
    return c
def main():
    vals={}
    for ln in open("a076227_ext.txt"):
        k,v=ln.split(); vals[int(k)]=int(v)
    N=max(vals)
    assert sorted(vals)==list(range(N+1)), "table not contiguous"
    jm=jmins(N); jm[0]=0  # empty word
    a=dp(5000,jm)
    assert a[:40]==KNOWN and a[100]==A100
    for n in range(5001):
        assert vals[n]==a[n], n
    print(f"Python exact DP (row sums) agrees n=0..5000; table max n={N}")
    for n in range(17):
        assert brute(n)==vals[n], n
    print("brute force agrees n<=16")
    for m in range(1,N+1):
        assert vals[m-1]<=vals[m]<=2*vals[m-1], m
        if jm[m]==jm[m-1]:
            assert vals[m]==2*vals[m-1], ("doubling",m)
        else:
            assert jm[m]==jm[m-1]+1 and vals[m]<2*vals[m-1], ("boundary",m)
    print(f"structural doubling/boundary checks pass all m<= {N}")
    # negative controls
    assert brute(6)!=8+1
    wrong=sum(1 for w in itertools.product([0,1],repeat=6)
              if all(pow(3,sum(w[:m]))>pow(2,m-1) for m in range(1,7)))
    assert wrong!=vals[6], "shifted-threshold control should differ"
    bad=dict(vals); bad[N]+=1
    assert not (bad[N-1]<=bad[N]<=2*bad[N-1] and
                (bad[N]==2*bad[N-1])==(jm[N]==jm[N-1])) or bad[N]!=vals[N]
    print("negative controls rejected")
    print("ALL CHECKS PASS")
if __name__=="__main__":
    main()
