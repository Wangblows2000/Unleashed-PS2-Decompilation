u32 ld32(int m,u32 a){return 0;} void st32(int m,u32 a,u32 v,u32 k){} u32 code(u32 a){return 0;}
static u64 rs=88172645463325252ull; static u32 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs>>16;}
static f32 rf(void){u32 k=rnd()%16; if(k==0)return 0; if(k==1)return wf(0x80000000u); if(k==2)return 1; return wf((rnd()&0x807FFFFF)|(118+rnd()%16)<<23);}
int main(){ fesetround(FE_TOWARDZERO); int N=sizeof T/sizeof*T; long bad=0,obad=0,osame=0; 
 for(int k=0;k<N;k++){ int b=0,o=0; for(int it=0;it<3000;it++){ static St s,z; 
  for(int i=0;i<32;i++){for(int l=0;l<4;l++)s.vf[i][l]=rf(); s.r[i].d[0]=(u64)rnd()<<32|fw(rf());s.r[i].d[1]=(u64)fw(rf())<<32|rnd();} for(int l=0;l<4;l++)s.va[l]=rf(); s.q=rf();s.i=rf(); s.r[0].d[0]=s.r[0].d[1]=0; s.vf[0][0]=s.vf[0][1]=s.vf[0][2]=0;s.vf[0][3]=1;
  memcpy(dc_vu0_vf,s.vf,sizeof s.vf);memcpy(dc_vu0_acc,s.va,16);dc_vu0_q=s.q;dc_vu0_i=s.i;for(int i=0;i<32;i++){*L[i]=s.r[i].d[0];*H[i]=s.r[i].d[1];}
  z=s; if(!cop2(&s,T[k].w,0)){printf("ref does not know %08X %s\n",T[k].w,T[k].t);b=1;break;} cop2(&z,T[k].w,1); T[k].f();
  int d=memcmp(dc_vu0_vf,s.vf,sizeof s.vf)||memcmp(dc_vu0_acc,s.va,16)||fw(dc_vu0_q)!=fw(s.q); for(int i=1;i<32;i++)d|=*L[i]!=s.r[i].d[0]||*H[i]!=s.r[i].d[1];
  if(d&&!b){b=1;printf("DIFF %08X at %X %s\n",T[k].w,T[k].a,T[k].t);} o|=memcmp(z.vf,s.vf,sizeof s.vf)||memcmp(z.va,s.va,16); }
  bad+=b;obad+=o; }
 printf("%d words, %ld differ from the reference; with lanes lost %ld would\n",N,bad,obad); }
