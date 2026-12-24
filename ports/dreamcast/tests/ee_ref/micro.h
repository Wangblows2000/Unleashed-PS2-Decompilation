// own VU0 micro mode reference on the instruction pairs: VF stalls per field, Q after its latency, MAC flags after 4 cycles, delay slots
static u32 MI[512][2]; static int micro_n; static long micro_unk;
static long vub;
static int vumicro(St*s,u32 pc){ long t=0; static long rdy[32][4]; memset(rdy,0,sizeof rdy); long qr=0; f32 qp=0; int qpend=0; static struct{long t;u32 v;} fl[4096]; int nf=0; fl[nf].t=-100; fl[nf++].v=s->mac; int left=-1; u32 br=0; int brk_=0;
  for(int g=0;g<3000;g++){ u32 lo=MI[pc&511][0],up=MI[pc&511][1]; int I_=up>>31,E_=up>>30&1; u32 u=0x4A000000u|(up&0x1FFFFFF);
    int dest=u>>21&15,ft=u>>16&31,fs=u>>11&31,fu=u&63,ix=(u>>6&31)<<2|(u&3); int dm=0,fsm=0,ftm=0; for(int l=0;l<4;l++)if(dest>>(3-l)&1)dm|=1<<l;
    int nop=fu>=60&&ix==47; if(!nop){ fsm=dm; ftm=dm; if(fu<28||(fu>=60&&(ix<16||(ix>=24&&ix<28))))ftm=1<<(fu&3); if((fu>=28&&fu<40)||(fu>=60&&(ix>=28&&ix<40)))ftm=0; if(fu==46||(fu>=60&&ix==46))fsm=ftm=7; }
    t++; for(int l=0;l<4;l++){ if(fsm>>l&1&&rdy[fs][l]>t)t=rdy[fs][l]; if(ftm>>l&1&&rdy[ft][l]>t)t=rdy[ft][l]; }
    u32 op=lo>>25; int ld=lo>>21&15,lt=lo>>16&31,ls=lo>>11&31,li=lo>>6&31,ln=(lo>>6&31)<<2|(lo&3),lk=0; enum{NOP,MOVE,MR32,DIV,SQRT,RSQRT,WAITQ,ALU,BR,FM}; f32 a=0,b=0; int lsm=0,ldm=0; for(int l=0;l<4;l++)if(ld>>(3-l)&1)ldm|=1<<l;
    if(!I_){ if(op==0x40&&(lo&63)>=60){ if(ln==48){lk=ld&&lt?MOVE:NOP;lsm=lk?ldm:0;} else if(ln==49){lk=lt?MR32:NOP;for(int l=0;l<4;l++)if(ldm>>l&1)lsm|=1<<((l+1)&3);} else if(ln==56)lk=DIV; else if(ln==57)lk=SQRT; else if(ln==58)lk=RSQRT; else if(ln==59)lk=WAITQ; else {micro_unk++;return -1;} }
      else if(op==0x40&&((lo&63)==48||(lo&63)==49||(lo&63)==50||(lo&63)==52||(lo&63)==53))lk=ALU; else if(op==8||op==9)lk=ALU; else if(op==0x1A)lk=FM; else if(op==0x28||op==0x29||op==0x20||(op>=0x2C&&op<=0x2F))lk=BR; else {micro_unk++;return -1;} }
    for(int l=0;l<4;l++)if(lsm>>l&1&&rdy[ls][l]>t)t=rdy[ls][l];
    int lf=lo>>21&3,lg=lo>>23&3; if(lk==DIV||lk==RSQRT){if(rdy[ls][lf]>t)t=rdy[ls][lf];} if(lk==DIV||lk==RSQRT||lk==SQRT){if(rdy[lt][lg]>t)t=rdy[lt][lg]; if(qpend&&qr>t)t=qr;} if(lk==WAITQ&&qpend&&qr>t)t=qr;
    if(qpend&&t>=qr){s->q=qp;qpend=0;}
    St o=*s; o.vf[0][0]=o.vf[0][1]=o.vf[0][2]=0;o.vf[0][3]=1; *s=o; u32 mac0=s->mac;
    if(!nop){ if(!cop2(s,u,0)){micro_unk++;return -1;} s->vf[0][0]=s->vf[0][1]=s->vf[0][2]=0;s->vf[0][3]=1; int isacc=fu>=60&&!(ix>=16&&ix<24)&&ix!=29; int d=fu>=60?(isacc?0:ft):(u>>6&31); if(d)for(int l=0;l<4;l++)if((fu==46?7:dm)>>l&1)rdy[d][l]=t+4; if(!(fu>=60&&ix==29)&&!(fu<60&&(fu>>2==4||fu>>2==5||fu==29||fu==31||fu==43||fu==47))){ if(nf>4000)nf=1; fl[nf].t=t; fl[nf++].v=s->mac; } } (void)mac0;
    int upd=fu>=60?-1:(int)(u>>6&31);
    switch(lk){ case MOVE: case MR32: if(lt)for(int l=0;l<4;l++)if(ldm>>l&1){ if(upd==lt)continue; s->vf[lt][l]=o.vf[ls][lk==MR32?(l+1)&3:l]; rdy[lt][l]=t+4; } break;
      case DIV: qp=vudiv(o.vf[ls][lf],o.vf[lt][lg]); qr=t+7; qpend=1; break; case SQRT: qp=sqrtf(fabsf(o.vf[lt][lg])); qr=t+7; qpend=1; break; case RSQRT: qp=vursq(o.vf[ls][lf],o.vf[lt][lg]); qr=t+13; qpend=1; break;
      case ALU: { u32 x=s->vi[ls&15],y=s->vi[lt&15],r; int d=li&15; if(op==0x40){int f=lo&63; if(f==48)r=x+y; else if(f==49)r=x-y; else if(f==52)r=x&y; else if(f==53)r=x|y; else {r=x+((s32)(li<<27)>>27);d=lt&15;}} else {u32 im=(lo&0x7FF)|(lo>>21&15)<<11; r=op==8?x+im:x-im; d=lt&15;} if(d)s->vi[d]=r&0xFFFF; } break;
      case FM: { u32 m=0; for(int i=nf-1;i>=0;i--)if(fl[i].t+4<=t){m=fl[i].v;break;} if(lt&15)s->vi[lt&15]=m&s->vi[ls&15]; } break;
      case BR: { s32 im=(s32)(lo<<21)>>21; s32 x=(int16_t)s->vi[ls&15],y=(int16_t)s->vi[lt&15]; int tk=op==0x20||(op==0x28&&x==y)||(op==0x29&&x!=y)||(op==0x2C&&x<0)||(op==0x2D&&x>0)||(op==0x2E&&x<=0)||(op==0x2F&&x>=0); if(tk){br=pc+1+im;brk_=2;} } break; }
    if(I_)s->i=wf(lo);
    vub++; if(left==0)break; if(left>0)left--; if(E_)left=0; pc++; if(brk_&&!--brk_)pc=br; else if(brk_==1&&0){} }
  if(qpend)s->q=qp; s->mac=fl[nf-1].v; return 0; }
