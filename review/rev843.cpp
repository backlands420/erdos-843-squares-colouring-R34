// independent: from-scratch bitset computation per colouring, no DFS sharing
#include <bitset>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <omp.h>
typedef std::bitset<6000> B;
int main(int argc,char**argv){ int R=atoi(argv[1]); int S=R*(R+1)*(2*R+1)/6; long long best=-1,cnt=0,bm=-1; long long N=1LL<<(R-1);
 #pragma omp parallel
 { long long lb=-1,lc=0,lm=-1;
   #pragma omp for schedule(static)
   for(long long m=0;m<N;m++){ B a,b; a[0]=1;b[0]=1; a|=a<<1; // square 1 red
     for(int i=2;i<=R;i++){ if((m>>(i-2))&1) b|=b<<(i*i); else a|=a<<(i*i); }
     B u=a|b; long long w=S+1-(long long)u.count(); if(w>lb){lb=w;lc=1;lm=m;} else if(w==lb) lc++; }
   #pragma omp critical
   { if(lb>best){best=lb;cnt=lc;bm=lm;} else if(lb==best){cnt+=lc; if(lm<bm)bm=lm;} } }
 printf("R=%d W=%lld attaining=%lld mask=%lld\n",R,best,cnt,bm); }
