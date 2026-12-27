// Second implementation, full range: DP modulo three independent moduli
// (1e9+7, 998244353, 2^64 natural overflow), explicit row sums each step
// (not the total recurrence). Prints "m r1 r2 r3" for m=0..N.
// jmin decided exactly with long double seed + correction is NOT used:
// jmin recomputed from integer recurrence jmin[m]=jmin[m-1] or +1 using
// comparison 3^{j} vs 2^m maintained in __int128-free way via logarithms
// with wide margin check: |j*log3 - m*log2| is never tiny for m<=20000
// except checked in verify.py exactly; here we instead read jmin from
// stdin? No: compute with long double and assert margin > 1e-12 relative.
// The exact Python verifier independently certifies all jmin.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
int main(int argc,char**argv){
  int N=argc>1?atoi(argv[1]):20000;
  const uint64_t P1=1000000007ULL,P2=998244353ULL;
  uint64_t *r1=calloc(N+1,sizeof(uint64_t));
  uint64_t *r2=calloc(N+1,sizeof(uint64_t));
  uint64_t *r3=calloc(N+1,sizeof(uint64_t));
  r1[0]=r2[0]=r3[0]=1;
  printf("0 1 1 1\n");
  long double lg=logl(2.0L)/logl(3.0L);
  for(int m=1;m<=N;m++){
    int jm=(int)floorl(m*lg)+1; // least j with j > m*log3(2)
    // margin assert
    long double frac=m*lg-floorl(m*lg);
    if(frac<1e-9L||frac>1-1e-9L){ fprintf(stderr,"margin fail %d\n",m); return 2; }
    for(int jj=m;jj>=jm;jj--){
      r1[jj]=(r1[jj]+r1[jj-1])%P1;
      r2[jj]=(r2[jj]+r2[jj-1])%P2;
      r3[jj]=r3[jj]+r3[jj-1];
    }
    for(int jj=0;jj<jm;jj++) r1[jj]=r2[jj]=r3[jj]=0;
    uint64_t s1=0,s2=0,s3=0;
    for(int jj=jm;jj<=m;jj++){ s1=(s1+r1[jj])%P1; s2=(s2+r2[jj])%P2; s3+=r3[jj]; }
    printf("%d %llu %llu %llu\n",m,(unsigned long long)s1,
           (unsigned long long)s2,(unsigned long long)s3);
    if(m%2000==0) fprintf(stderr,"modcheck checkpoint %d\n",m);
  }
  return 0;
}
