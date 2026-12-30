// Confere a regra "3 damas x 1 na grande diagonal: 5 lances" contra a tabela: resolve 3x1 damas com as duas contagens (kc e kd) ao mesmo tempo.
#include "tb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static u8 *W[2]; // W[lado a jogar][ix*11+kd] = menor r (jogadas restantes) em que o lado das 3 damas ganha; 0 = não ganha
static int ix(const Pos *p){ int k=__builtin_ctz(p->c[1]),a[3],i=0; for(u32 x=p->c[0];x;x&=x-1)a[i++]=__builtin_ctz(x); return ((a[0]*32+a[1])*32+a[2])*32+k; }
int main(void){ dama_init(); tb_init(); u8*b=malloc(tb_bytes()); FILE*f=fopen("motor/finais.bin","rb"); fread(b,1,tb_bytes(),f); TBD=b;
  for(int s=0;s<2;s++) W[s]=calloc(1<<20,11);
  Pos *L=malloc(sizeof(Pos)*400000); int n=0;
  for(int i=0;i<32;i++)for(int j=i+1;j<32;j++)for(int k=j+1;k<32;k++)for(int o=0;o<32;o++){ if(o==i||o==j||o==k)continue; for(int s=0;s<2;s++){ Pos p={{1u<<i|1u<<j|1u<<k,1u<<o},1u<<i|1u<<j|1u<<k|1u<<o,s,0,0}; L[n++]=p; } }
  for(int r=1;r<=40;r++){ int ch=0;
    for(int i=0;i<n;i++) for(int kd=0;kd<11;kd++){ Pos p=L[i]; if(kd&&!diag3(&p))break; p.kd=kd; u8*w=&W[p.side][ix(&p)*11+kd]; if(*w)continue; if(kd>=10)continue; Move m[MAXMOVES]; int k=gen(&p,m),win=p.side?1:0; 
      for(int x=0;x<k;x++){ Pos q; make(&p,&m[x],&q); int v; if(!q.c[1])v=1; else if(m[x].nc){int nn; Pos z=q; if(has_cap(&z,z.side)) v=1; // quem tem mais damas come a única dama
            else v=tb_probe(&z,&nn)==2; }
          else { int wr=W[q.side][ix(&q)*11+q.kd]; v=wr&&wr<=r-1; }
        if(p.side==0){ if(v){win=1;break;} } else if(!v){win=0;break;} }
      if(!k) win=p.side; if(win){*w=r;ch++;} }
    if(!ch&&r>1){printf("estável em r=%d\n",r);break;} }
  long d0=0,dk=0,tot=0; int ex=0; for(int i=0;i<n;i++){ Pos p=L[i]; if(has_cap(&p,p.side))continue; int nn; int t=tb_probe(&p,&nn); int tw=(t==2&&!p.side)||(t==0&&p.side); for(int kd=0;kd<10;kd++){ if(kd&&!diag3(&p))break; int w=W[p.side][ix(&p)*11+kd]; int win=w>0; tot++; if(win!=tw){ if(kd)dk++; else d0++; } else if(win&&kd==0&&w!=nn&&!(nn==0&&w==1)) ex++; } }
  printf("%ld estados, diferenças com kd=0: %ld, com kd>0: %ld, distâncias diferentes: %d\n",tot,d0,dk,ex); int mx=0; long hk[11]={0}; for(int i=0;i<n;i++){Pos p=L[i]; if(!diag3(&p)||has_cap(&p,p.side))continue; for(int kd=0;kd<10;kd++) if(W[p.side][ix(&p)*11+kd]) hk[kd]++;} for(int k=0;k<10;k++)printf("kd%d:%ld ",k,hk[k]); printf("\n"); }
