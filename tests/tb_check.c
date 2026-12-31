// gcc -O3 -march=native -w -Imotor -o /tmp/tbv tests/tb_check.c motor/dama.c motor/tb.c -lm && /tmp/tbv motor/finais.bin
// confere a tabela: valor de cada posição (kc=0) tem de sair dos valores dos filhos, com make() do próprio motor
#include "tb.h"
#include <stdio.h>
#include <stdlib.h>
#define POP __builtin_popcount
static int val(const Pos*p){ // 0 perde 1 empata 2 ganha, resolvendo capturas
  Move m[MAXMOVES]; int n=gen(p,m); if(!n)return 0; if(ruled(p))return 1; if(!has_cap(p,p->side)){int d;return tb_probe(p,&d);} int b=0; for(int i=0;i<n&&b<2;i++){Pos q; make(p,&m[i],&q); int v=q.c[q.side]?2-val(&q):2; if(v>b)b=v;} return b; }
int main(int c,char**v){ dama_init(); tb_init(); u8*b=malloc(tb_bytes()); FILE*f=fopen(v[1],"rb"); fread(b,1,tb_bytes(),f); TBD=b; long tot[5][5][2]={0},bad[5][5][2]={0}; int show=0; u64 s=88172645463325252ull;
  for(long it=0;it<6000000;it++){ Pos p={{0,0},0,0,0,0}; int n=2+it%3; int ok=1; for(int i=0;i<n;i++){ s^=s<<13;s^=s>>7;s^=s<<17; int q=s>>20&31,sd=i<2?i:s>>30&1,k=s>>35&1; if(((p.c[0]|p.c[1])>>q&1)||(!k&&(sd?q<4:q>27))){ok=0;break;} p.c[sd]|=1u<<q; if(k)p.k|=1u<<q; }
    if(!ok)continue; p.side=s>>40&1; p.key=pos_key(&p); if(has_cap(&p,p.side))continue; Move m[MAXMOVES]; int g=gen(&p,m); if(!g)continue; int d,t=tb_probe(&p,&d),b2=0; for(int i=0;i<g;i++){Pos q; make(&p,&m[i],&q); int w=2-val(&q); if(w>b2)b2=w;}
    int S5=short_end(&p); int a=POP(p.c[0]&~p.k)+POP(p.c[1]&~p.k); tot[n][a][S5]++; if(t!=b2){bad[n][a][S5]++; if(show++<8)printf("dif c %x %x k %x lado %d s5 %d tab %d(%d) filhos %d\n",p.c[0],p.c[1],p.k,p.side,S5,t,d,b2);} }
  for(int n=2;n<5;n++)for(int a=0;a<=n;a++)for(int z=0;z<2;z++)if(tot[n][a][z])printf("%d peças %d pedras final5=%d: %ld posições %ld erradas\n",n,a,z,tot[n][a][z],bad[n][a][z]); }
