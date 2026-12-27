// Exact a(n) = OEIS A076227: binary words length n with
// 3^{ones in every prefix} > 2^{prefix length} (Terras surviving residues).
// DP over (length m, ones j), in place descending in j:
//   dp_m[j] = dp_{m-1}[j] + dp_{m-1}[j-1]  for j >= jmin[m], else 0,
// where jmin[m] = least j with 3^j > 2^m, decided exactly by maintaining
// 2^m and 3^j as base-1e18 big integers (multiply by small int, compare).
// Descending j is valid: dp[j-1] is still the old row when dp[j] updates.
// Total recurrence (proved in README): a(m) = 2*a(m-1) if jmin[m]=jmin[m-1],
// else a(m) = 2*a(m-1) - dp_{m-1}[jmin[m-1]] (boundary term copied first).
// Own base-1e18 big integers, addition/subtraction only. No floats.
// Checkpoint: output flushed every 500 rows; progress to stderr.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define BASE 1000000000000000000ULL
typedef struct { uint64_t *d; int n, cap; } Big;
static void big_init(Big*b){b->d=NULL;b->n=0;b->cap=0;}
static void big_reserve(Big*b,int cap){
  if(cap>b->cap){ int nc=b->cap?b->cap*2:8; while(nc<cap)nc*=2;
    b->cap=nc; b->d=realloc(b->d,(size_t)b->cap*sizeof(uint64_t)); } }
static void big_set_u32(Big*b,uint64_t v){ big_reserve(b,1); b->d[0]=v; b->n=v?1:0; }
static void big_copy(Big*r,const Big*a){
  big_reserve(r,a->n?a->n:1); memcpy(r->d,a->d,(size_t)a->n*sizeof(uint64_t)); r->n=a->n; }
// r += a  (r may not alias a)
static void big_addto(Big*r,const Big*a){
  int n=r->n>a->n?r->n:a->n; big_reserve(r,n+1);
  uint64_t carry=0;
  for(int i=0;i<n;i++){
    uint64_t s=carry+(i<r->n?r->d[i]:0)+(i<a->n?a->d[i]:0); // < 2*BASE
    if(s>=BASE){ s-=BASE; carry=1; } else carry=0;
    r->d[i]=s; }
  r->n=n; if(carry) r->d[r->n++]=carry;
  while(r->n>0 && r->d[r->n-1]==0) r->n--; }
// r = 2*r - a, requires 2*r >= a
static void big_double_sub(Big*r,const Big*a){
  big_reserve(r,r->n+1);
  uint64_t carry=0;
  for(int i=0;i<r->n;i++){ uint64_t s=2ULL*r->d[i]+carry; // < 2*BASE
    if(s>=BASE){ s-=BASE; carry=1; } else carry=0;
    r->d[i]=s; }
  if(carry) r->d[r->n++]=carry;
  int64_t borrow=0;
  for(int i=0;i<r->n;i++){
    int64_t s=(int64_t)r->d[i]-borrow-(i<a->n?(int64_t)a->d[i]:0);
    if(s<0){ s+=BASE; borrow=1; } else borrow=0;
    r->d[i]=(uint64_t)s; }
  if(borrow){ fprintf(stderr,"ERROR: negative total\n"); exit(2); }
  while(r->n>0 && r->d[r->n-1]==0) r->n--; }
static void big_mul_small(Big*b,uint64_t m){ // m<=3, product < 2^63
  unsigned __int128 carry=0;
  for(int i=0;i<b->n;i++){ unsigned __int128 s=(unsigned __int128)b->d[i]*m+carry;
    b->d[i]=(uint64_t)(s%BASE); carry=s/BASE; }
  while(carry){ big_reserve(b,b->n+1); b->d[b->n++]=(uint64_t)(carry%BASE); carry/=BASE; } }
static int big_cmp(const Big*a,const Big*b){
  if(a->n!=b->n) return a->n<b->n?-1:1;
  for(int i=a->n-1;i>=0;i--) if(a->d[i]!=b->d[i]) return a->d[i]<b->d[i]?-1:1;
  return 0; }
static void big_print(FILE*f,const Big*b){
  if(b->n==0){ fputc('0',f); return; }
  fprintf(f,"%llu",(unsigned long long)b->d[b->n-1]);
  for(int i=b->n-2;i>=0;i--) fprintf(f,"%018llu",(unsigned long long)b->d[i]); }
int main(int argc,char**argv){
  int N=argc>1?atoi(argv[1]):20000;
  const char*out=argc>2?argv[2]:"a076227_ext.txt";
  int *jmin=malloc((size_t)(N+1)*sizeof(int));
  Big pow2,pow3; big_init(&pow2); big_init(&pow3);
  big_set_u32(&pow2,1); big_set_u32(&pow3,1);
  int j=0;
  for(int m=0;m<=N;m++){
    while(big_cmp(&pow3,&pow2)<=0){ big_mul_small(&pow3,3); j++; }
    jmin[m]=j; big_mul_small(&pow2,2);
  }
  // exact threshold sanity: 3^{jmin[m]} > 2^m >= 3^{jmin[m]-1} is by
  // construction (pow3 only multiplied while <= pow2, jmin nondecreasing,
  // increments by at most 1 since 3^{j} > 2^{m-1} => 3^{j+1} > 2^m as 3>2... 
  // precisely 3^{j+1}=3*3^j > 3*2^{m-1} > 2^m).
  jmin[0]=0; // empty word: dp_0[0]=1 by definition
  for(int m=1;m<=N;m++)
    if(jmin[m]<jmin[m-1] || jmin[m]>jmin[m-1]+1){
      fprintf(stderr,"ERROR jmin jump at %d\n",m); return 2; }
  Big *dp=calloc((size_t)N+1,sizeof(Big));
  big_set_u32(&dp[0],1);
  Big total,boundary; big_init(&total); big_init(&boundary);
  big_set_u32(&total,1);
  FILE*f=fopen(out,"w"); if(!f) return 1;
  fprintf(f,"0 1\n");
  for(int m=1;m<=N;m++){
    int jm=jmin[m], jp=jmin[m-1];
    if(jm==jp+1) big_copy(&boundary,&dp[jp]); else big_set_u32(&boundary,0);
    for(int jj=m;jj>=jm;jj--) big_addto(&dp[jj],&dp[jj-1]);
    for(int jj=jp;jj<jm;jj++) dp[jj].n=0;
    big_double_sub(&total,&boundary);
    fprintf(f,"%d ",m); big_print(f,&total); fputc('\n',f);
    if(m%500==0){ fflush(f); fprintf(stderr,"checkpoint %d\n",m); }
  }
  fclose(f);
  fprintf(stderr,"done N=%d\n",N);
  return 0;
}
