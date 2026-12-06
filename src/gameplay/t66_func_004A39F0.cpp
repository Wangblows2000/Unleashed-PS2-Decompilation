#include "common.h"
extern "C" void CTextureSwap_Construct(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void CTextureSwap_Destruct();
extern "C" s32 func_005096A0(void* p, void* k);
extern "C" char D_00877240[];
extern "C" char D_008982E0[];
extern "C" char D_00872C60;
extern "C" void* D_00873C08;
extern "C" s32 D_00815CA0[];
static inline void* inst4A39F0() {
    if (D_00873C08 == 0) {
        if (D_00872C60 == 0) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, CTextureSwap_Destruct, D_008982E0);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
struct E4A39F0 { s32 f0; s32 f4; s32 f8; char pad[0x40 - 0xC]; };
struct O4A39F0 { char pad[0x298]; E4A39F0 e[1][3]; };
extern "C" s32 func_004A39F0(O4A39F0* self, s32 a, s32 b) {
    if (self->e[a][b].f8 != D_00815CA0[0]) return func_005096A0(inst4A39F0(), &self->e[a][b].f8);
    return self->e[a][b].f0;
}
