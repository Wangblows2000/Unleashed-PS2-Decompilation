#include "common.h"
extern "C" void func_00286560(void* p, s32 f);
extern "C" void* func_0028DEF0(s32 n, const void* f, s32 l);
extern "C" u8 D_007CB6C0[];
struct S25X { char pad0[0x80]; s32 w80, w84, w88, w8c, w90, w94; f32 f98; char pad1[8]; char sub[8]; s32 wac, wb0; char pad2[0x18]; s32 wcc, wd0; char pad3[0x10]; s32 we4; char pad4[8]; s32 wf0; void* wf4; };
extern "C" void CsdmScene_ResetState(S25X* o) {
    o->w84 = 0;
    o->w88 = 0;
    o->wcc = -1;
    o->w90 = 0;
    o->w94 = 0;
    o->f98 = 1.0f;
    o->w8c = 0;
    func_00286560(o->sub, 0);
    o->wac = 0;
    o->wb0 = 0;
    o->we4 = 0;
    o->wd0 = 0;
    o->wf0 = 0;
    o->w80 = 0;
    if (!o->wf4) o->wf4 = func_0028DEF0(0x34, D_007CB6C0, 0xAE);
}
/* CsdmScene_ResetState was func_00286C50 (address 0x00286C50); evidence: analysis/naming/names.csv */
