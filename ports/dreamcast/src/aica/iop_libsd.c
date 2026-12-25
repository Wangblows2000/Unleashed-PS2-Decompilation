/* libsd imports of AOT-translated IOP modules -> aica_sd.c (callers already hold the IOP lock). */
#include <stdio.h>
#include "iop_rt.h"
#include "aica_sd.h"
IMP(libsd_4)  { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; aica_sd_init(); return 0; }                 /* sceSdInit */
IMP(libsd_5)  { (void)a2; (void)a3; (void)sp; aica_sd_set_param(a0 & 0xFFFF, a1 & 0xFFFF); return 0; }       /* sceSdSetParam */
IMP(libsd_6)  { (void)a1; (void)a2; (void)a3; (void)sp; a0 &= 0xFFFF; return (a0 >> 8 == 5 ? aica_sd_sounding(a0) : aica_sd_get_param(a0)) & 0xFFFF; }    /* sceSdGetParam */
IMP(libsd_7)  { (void)a2; (void)a3; (void)sp; aica_sd_set_switch(a0 & 0xFFFF, a1); return 0; }               /* sceSdSetSwitch */
IMP(libsd_8)  { (void)a1; (void)a2; (void)a3; (void)sp; return aica_sd_get_switch(a0 & 0xFFFF); }            /* sceSdGetSwitch */
IMP(libsd_9)  { (void)a2; (void)a3; (void)sp; aica_sd_set_addr(a0 & 0xFFFF, a1); return 0; }                 /* sceSdSetAddr */
IMP(libsd_11) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 0; }                                 /* sceSdSetCoreAttr */
IMP(libsd_17) {                                                                                                /* sceSdVoiceTrans */
    return (u32)aica_sd_voice_trans((s16)a0, a1 & 0xFFFF, (const void *)(uintptr_t)a2, a3, SARG(sp, 0));
}
IMP(libsd_19) { (void)a0; (void)a1; (void)a2; (void)a3; (void)sp; return 1; }                                 /* sceSdVoiceTransStatus */
IMP(libsd_23) {                                                                                                /* sceSdSetEffectAttr */
    (void)a1; (void)a2; (void)a3; (void)sp;
    static int told;
    if (!told++) printf("AICA-SD: sceSdSetEffectAttr(core %lu): SPU2 reverb not reproduced (no AICA DSP program)\n", (unsigned long)a0);
    return 0;
}
