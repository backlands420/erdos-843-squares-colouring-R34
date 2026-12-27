// W(R): max over 2-colourings of {1^2..R^2} of #integers in [0,S_R] not a monochromatic subset sum (0 counts as the empty sum).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <cstdint>
#include <omp.h>
typedef uint64_t u64;
static int R, SW; static int sq[64];
struct Best { int w; u64 cnt; u64 mask; };
static inline void shl_or(const u64*src,u64*dst,int sh,int W){ // dst = src | (src<<sh)
  int ws=sh>>6, bs=sh&63;
  for(int i=0;i<W;i++){ u64 v=src[i]; if(i>=ws){ u64 lo=src[i-ws]<<bs; u64 hi=(bs&&i-ws-1>=0)?src[i-ws-1]>>(64-bs):0; v|=lo|hi; } dst[i]=v; }
}
static int S;
static void dfs(int lvl,u64*red,u64*blue,u64 mask,Best&b,int W,std::vector<u64>&pool){
  if(lvl>R){ int pc=0; for(int i=0;i<W;i++) pc+=__builtin_popcountll(red[i]|blue[i]); int w=S+1-pc; if(w>b.w){b.w=w;b.cnt=1;b.mask=mask;} else if(w==b.w) b.cnt++; return; }
  u64*nr=&pool[(size_t)lvl*2*W]; u64*nb=nr+W;
  // lvl-th square -> red
  shl_or(red,nr,sq[lvl],W); dfs(lvl+1,nr,blue,mask,b,W,pool);
  // -> blue (bit lvl-1... mask bit (lvl-2) means square lvl is blue)
  shl_or(blue,nb,sq[lvl],W); dfs(lvl+1,red,nb,mask|(1ULL<<(lvl-2)),b,W,pool);
}
int main(int argc,char**argv){
  R=atoi(argv[1]); S=0; for(int i=1;i<=R;i++){ sq[i]=i*i; S+=i*i; } int W=(S+64)/64; SW=W;
  int split=R>=8?5:0; // colourings of squares 2..(1+split) fixed per task
  int ntask=1<<split; Best glob{-1,0,0};
  #pragma omp parallel
  { Best loc{-1,0,0}; std::vector<u64> pool((size_t)(R+3)*2*W);
    #pragma omp for schedule(dynamic,1)
    for(int t=0;t<ntask;t++){
      std::vector<u64> a(W,0),bv(W,0); a[0]=1; bv[0]=1; // 1^2 red: red set={0,1}
      // red includes empty sum 0; blue includes 0 too
      std::vector<u64> r(W),b2(W); // apply square 1 to red
      shl_or(a.data(),r.data(),1,W); b2=bv; u64 mask=0;
      for(int j=0;j<split;j++){ int sqi=j+2; if((t>>j)&1){ std::vector<u64> nb(W); shl_or(b2.data(),nb.data(),sq[sqi],W); b2=nb; mask|=1ULL<<(sqi-2);} else { std::vector<u64> nr(W); shl_or(r.data(),nr.data(),sq[sqi],W); r=nr; } }
      Best tb{-1,0,0};
      dfs(split+2,r.data(),b2.data(),mask,tb,W,pool);
      if(tb.w>loc.w) loc=tb; else if(tb.w==loc.w) loc.cnt+=tb.cnt;
    }
    #pragma omp critical
    { if(loc.w>glob.w) glob=loc; else if(loc.w==glob.w){ glob.cnt+=loc.cnt; if(loc.mask<glob.mask) glob.mask=loc.mask; } }
  }
  printf("R=%d S=%d W=%d attaining=%llu mask=%llu\n",R,S,glob.w,(unsigned long long)glob.cnt,(unsigned long long)glob.mask);
}
