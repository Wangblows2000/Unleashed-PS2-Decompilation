#include "common.h"
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u64)(ofx) | ((u64)(ofy) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u64)(scax0) | ((u64)(scax1) << 16) | ((u64)(scay0) << 32) | ((u64)(scay1) << 48))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))
struct Env {
    u32 w, h, psm, addr;
    u64 frame, xyoffset, scissor, zbuf, test, tex0;
};
extern "C" s32 func_00539240(Env* e, u32 tw, u32 th, u32 psm, u32 addr, u32 w, u32 h) {
    if (addr & 0x1FFF) return -1;
    if (tw > 10) return -1;
    if (th > 10) return -1;
    e->w = w;
    e->h = h;
    e->psm = psm;
    e->addr = addr;
    e->frame = SCE_GS_SET_FRAME(addr >> 13, w >> 6, psm, 0);
    e->xyoffset = SCE_GS_SET_XYOFFSET((0x800 - (w >> 1)) << 4, (0x800 - (h >> 1)) << 4);
    e->scissor = SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1);
    e->zbuf = SCE_GS_SET_ZBUF(addr >> 13, psm, 0);
    e->test = 0;
    e->tex0 = SCE_GS_SET_TEX0(addr >> 8, w >> 6, psm, tw, th, 1, 0, 0, 0, 0, 0, 0);
    return 0;
}
