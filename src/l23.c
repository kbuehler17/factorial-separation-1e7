/* Gap closure for N=1e7: the main sieve tests prime exponents l<=19. For n<=1e7 the only
   case with l>19 in Part C is d=+-c^l with c^l<=n, i.e. l=23, c=2, d=+-2^23, n>=2^23.
   This program checks n!+d != m^23 for 2^23<=n<=N, d=+-2^23, by witness primes q=1 mod 23, q>N:
   (n!+d mod q) nonzero and not a 23rd power residue, i.e. r^((q-1)/23) != 1 mod q. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 mulm(u64 a,u64 b,u64 m){return (u64)((u128)a*b%m);}
static u64 powm(u64 a,u64 e,u64 m){u64 r=1;while(e){if(e&1)r=mulm(r,a,m);a=mulm(a,a,m);e>>=1;}return r;}
static int isprime(u64 x){if(x<2)return 0;for(u64 p=2;p*p<=x;p++)if(x%p==0)return 0;return 1;}
int main(int argc,char**argv){
  long N=atol(argv[1]); const long L=23, D=1L<<23; enum{K=16}; u64 q[K],f[K]; int c=0;
  for(u64 x=N+1;c<K;x++) if(x%L==1&&isprime(x)){q[c]=x;f[c]=1;c++;}
  long tests=0,flags=0,hist[K+1]={0};
  for(long n=2;n<=N;n++){
    for(int i=0;i<K;i++) f[i]=mulm(f[i],n,q[i]);
    if(n<D) continue;
    for(int e=-1;e<=1;e+=2){ int w=0;
      for(int i=0;i<K&&!w;i++){ u64 r=(f[i]+(e>0?D:q[i]-D))%q[i]; tests++;
        if(r!=0 && powm(r,(q[i]-1)/L,q[i])!=1) w=i+1; }
      hist[w]++; if(!w){printf("FLAG n=%ld d=%ld\n",n,e*D);flags++;} } }
  printf("l=23 N=%ld cases=%ld witness_evals=%ld flags=%ld\nwitness index histogram:",N,2*(N-D+1),tests,flags);
  for(int i=0;i<=K;i++) if(hist[i]) printf(" %d:%ld",i,hist[i]); printf("\n");
}
