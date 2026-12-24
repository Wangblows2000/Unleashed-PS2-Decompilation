/* IOP clock conversions of src/aica/iop_env.c (us_to_clock, clock_to_us) against 64-bit arithmetic: small and large steps, steps back.
 * Run by tests/aica/host_eq.sh. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include CLK_SRC
int main(void){ uint64_t us=123456; long bad=0; for(long i=0;i<200000000/4;i++){ us+= i%1000==0? (uint64_t)rand()*7 : i%977==0? (uint64_t)-(rand()%5000) : rand()%9000; if(us>(1ull<<42)) us=rand();
 uint64_t c=us_to_clock(us); uint32_t s,u; if(c!=us*36864ull/1000ull) bad++; uint64_t cc=c+(i%3?0:rand()%100000); clock_to_us(cc,&s,&u); uint64_t w=cc*1000ull/36864ull; if(s!=(uint32_t)(w/1000000)||u!=w%1000000) bad++; }
 printf("clock: %ld wrong\n",bad); return bad!=0; }
