#include "common.h"
struct V3 { f32 x, y, z; };
struct W { V3 v; };
struct S { char pad[0x10C]; u8 b10C; char pad2[0x240 - 0x10D]; char m240[0x20]; W w; };
extern "C" W D_007688C0;
extern "C" void func_0067ECC8(void* p, s32 c, s32 n);
extern "C" void CAnalysisPadBase_vfunc02(S* s);
extern "C" void func_00503070(S* self) {
    func_0067ECC8(self->m240, 0, 0x20);
    CAnalysisPadBase_vfunc02(self);
    self->b10C = 1;
    self->w = D_007688C0;
}
