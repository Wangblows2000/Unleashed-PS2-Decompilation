#include "common.h"
extern "C" const s32 D_008160E0[];
extern "C" const s32 D_008160F8[];
extern "C" const s32 D_00816158[];
extern "C" const s32 D_00816550[];
extern "C" char D_008166F8[];
struct S { char pad[0xD4]; s32 nD4; s8 b[3]; char padDB[0x103 - 0xDB]; s8 b103; char pad104[0x6B0 - 0x104]; char o[0x18]; void* p6C8; };
extern "C" s32 func_00514350(void* o, s32 k);
extern "C" void func_005146C0(void* o, void* p, s32 n, s32 k, f32 t);
extern "C" void func_005144B0(void* o, s32 k);
extern "C" s32 func_00217440(void* o, s32 k, const char* s);
extern "C" void func_00346C30(void* p, s32 n);
extern "C" s32 func_00510E20(S* s) {
    if (func_00514350(s->o, D_008160E0[0]) || func_00514350(s->o, D_008160F8[0]) || func_00514350(s->o, D_00816158[0])) {
        if (func_00514350(s->o, D_00816158[0])) {
            func_005146C0(s->o, s->p6C8, s->nD4, D_00816158[0], 1.5f);
        }
        return 1;
    }
    func_005144B0(s->o, D_008160E0[0]);
    func_005144B0(s->o, D_008160F8[0]);
    func_005144B0(s->o, D_00816158[0]);
    if (s->b[0] != -1) func_005144B0(s->o, D_00816550[s->b[0]]);
    if (s->b[1] != -1) func_005144B0(s->o, D_00816550[s->b[1]]);
    if (s->b[2] != -1) func_005144B0(s->o, D_00816550[s->b[2]]);
    if (func_00217440(s->o, D_00816158[0], D_008166F8)) {
        func_00346C30(s->p6C8, 5);
        s->nD4 = -999;
        s->b103 = 0;
    }
    return 0;
}
