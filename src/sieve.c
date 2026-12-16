/* Factorial separation check: for 8<=n<=N, |d|<=n, prime l: n!+d != m^l (m>=2).
   Reduction (see notes.md):
   d=0: Bertrand.  d=+-1: l=2 n!-1 = 3 mod 4; n!+1 square tested here; odd l: literature (flagged in notes).
   d=+-P, P prime in (n/2,n]: v_P(n!+eP)=1+v_P(n!/P+e); need >=2. Pass over P mod P^2.
   else |d|>=2, all primes of d <= n/2 with v_P(n!)>v_P(d) (checked) => |d|=c^l.
   Witness test: prime q>N, q=1 mod l, (n!+d mod q) not an l-th power. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static long N;
static char *comp;
static int isprime_small(long x){return x>=2 && !comp[x];}
static int isprime(u64 x){ if(x<2)return 0; for(u64 p=2;p*p<=x;p++) if(x%p==0) return 0; return 1;}
static u64 mulm(u64 a,u64 b,u64 m){return (u64)((u128)a*b%m);}
#define NL 8
static int Ls[NL]={2,3,5,7,11,13,17,19};
static int NW[NL]={48,24,20,20,16,16,16,16};
static u64 W[NL][48]; static uint8_t *tab[NL][48]; static u64 fq[NL][48];
static int lidx(int l){for(int i=0;i<NL;i++) if(Ls[i]==l) return i; return -1;}
/* returns witness index+1, or 0 if none */
static int witness(int li, long d){
  for(int w=0;w<NW[li];w++){ u64 q=W[li][w]; long long r=((long long)fq[li][w]+d)%(long long)q; if(r<0)r+=q;
    if(r==0) continue; if(!(tab[li][w][r>>3]>>(r&7)&1)) return w+1; }
  return 0;
}
int main(int argc,char**argv){
  N=atol(argv[1]); long lo=argc>2?atol(argv[2]):8; const char*mode=argc>3?argv[3]:"ALL"; /* ALL | B0 | B1 | C */
  comp=calloc(N+2,1); for(long i=2;i*i<=N+1;i++) if(!comp[i]) for(long j=i*i;j<=N+1;j+=i) comp[j]=1;
  for(int li=0;li<NL;li++){ u64 q=N+1; int c=0; while(c<NW[li]){ q++; if(q%Ls[li]==1 && isprime(q)){
      W[li][c]=q; uint8_t*t=calloc(q/8+1,1); for(u64 x=1;x<q;x++){u64 y=1; for(int k=0;k<Ls[li];k++) y=mulm(y,x,q); t[y>>3]|=1<<(y&7);} tab[li][c]=t; fq[li][c]=1; c++; } } }
  long flags=0; long long tests=0; long hist[50]={0};
  /* Part B */
  long bsurv=0, bv3=0;
  if(mode[0]!='C'){
  char bname[64]; sprintf(bname,mode[0]=='B'?"B_survivors_%c.txt":"B_survivors.txt",mode[1]);
  FILE*fb=fopen(bname,"w");
  for(long P=2;P<=N;P++){ if(!isprime_small(P)) continue; if(mode[0]=='B' && (P%4==3)!=(mode[1]=='1')) continue; u64 M=(u64)P*P; u64 F=1;
    for(long j=2;j<P;j++) F=mulm(F,j,M); /* (P-1)! mod P^2 ; F = n!/P for n=P */
    for(long j=0;j<P;j++){ long n=P+j; if(n>N) break; if(j>0) F=mulm(F,(u64)n,M);
      if(n<lo) continue;
      for(int e=-1;e<=1;e+=2){ u64 t=(F+(e>0?1:M-1))%M; if(t%P) continue; bsurv++;
        int v=(t==0)?3:2; if(v>=3) bv3++;
        fprintf(fb,"%ld %d %ld v%s%d\n",n,e,P,v>=3?">=":"=",v); } } }
  fclose(fb); fprintf(stderr,"B done: survivors %ld, v>=3: %ld\n",bsurv,bv3);
  if(mode[0]=='B') return 0;
  if(system("sort -n -k1,1 -s B_survivors.txt -o B_survivors.txt")) return 1; }
  /* load survivors by n */
  FILE*fr=fopen("B_survivors.txt","r"); long sn; int se; long sP; char sv[8];
  int have=fscanf(fr,"%ld %d %ld %7s",&sn,&se,&sP,sv)==4;
  /* main loop over n */
  FILE*ff=fopen("flags.txt","w");
  for(long n=2;n<=N;n++){
    for(int li=0;li<NL;li++) for(int w=0;w<NW[li];w++) fq[li][w]=mulm(fq[li][w],n,W[li][w]);
    if(n<lo) continue;
    /* A: n!+1 square */
    { int r=witness(0,1); tests++; hist[r]++; if(!r){fprintf(ff,"A n=%ld\n",n);flags++;} }
    /* C: d=+-c^l */
    for(int li=0;li<NL;li++){ int l=Ls[li];
      for(long c=2;;c++){ long p=1; int ov=0; for(int k=0;k<l;k++){p*=c; if(p>n){ov=1;break;}} if(ov) break;
        /* check v_P(n!)>v_P(p) for primes P|c */
        long cc=c; int bad=0; for(long P=2;P<=cc;P++){ if(cc%P) continue; int vc=0; while(cc%P==0){cc/=P;vc++;}
          long vf=0; for(long t=n/P;t;t/=P) vf+=t; if(vf<=(long)vc*l) bad=1; }
        for(int e=-1;e<=1;e+=2){ long d=e*p;
          if(bad){fprintf(ff,"Cval n=%ld d=%ld l=%d\n",n,d,l);flags++;continue;}
          int r=witness(li,d); tests++; hist[r]++; if(!r){fprintf(ff,"C n=%ld d=%ld l=%d\n",n,d,l);flags++;} } } }
    /* B survivors at this n: v=2 -> square test; v>=3 -> flag */
    while(have && sn==n){ if(strcmp(sv,"v=2")==0){ int r=witness(0,se*sP); tests++; hist[r]++; if(!r){fprintf(ff,"B n=%ld d=%ld\n",n,se*sP);flags++;} }
      else { /* v>=3: rule out every prime l<=19 by witness; exact v<23 checked separately (bv3_check.py) */
        for(int li=0;li<NL;li++){ int r=witness(li,se*sP); tests++; hist[r]++; if(!r){fprintf(ff,"Bv3 n=%ld d=%ld l=%d\n",n,se*sP,Ls[li]);flags++;} } }
      have=fscanf(fr,"%ld %d %ld %7s",&sn,&se,&sP,sv)==4; }
    if(n%100000==0) fprintf(stderr,"n=%ld tests=%lld flags=%ld\n",n,tests,flags);
  }
  fclose(ff);
  printf("N=%ld tests=%lld flags=%ld Bsurv=%ld Bv3=%ld\nwitness index histogram:",N,tests,flags,bsurv,bv3);
  for(int i=0;i<50;i++) if(hist[i]) printf(" %d:%ld",i,hist[i]); printf("\n");
}
