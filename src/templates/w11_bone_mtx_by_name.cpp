// Family template (boss overlays): if the model at +0x594 exists and the name differs from D_@A0@
// (func_00681890, strcmp-like), look the matrix up with func_0039CCF0(model, name, out, base = this + 0x4D0)
// and return 1 when found; otherwise copy the base matrix (func_001FA490) and return 0. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W11_BONE_BY_NAME
#define DEF_W11_BONE_BY_NAME
struct W11BossBN {
    u8 unk0[0x4D0];
    u8 unk4D0[0x594 - 0x4D0];
    void* unk594;
};
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_0039CCF0(void* m, const char* name, void* out, void* base);
extern "C" void func_001FA490(void* out, void* in);
#endif
extern "C" char D_@A0@[];
extern "C" s32 func_@SELF@(W11BossBN* s, const char* name, void* out) {
    if (s->unk594 && func_00681890(name, D_@A0@)) {
        if (func_0039CCF0(s->unk594, name, out, s->unk4D0)) return 1;
    }
    func_001FA490(out, s->unk4D0);
    return 0;
}
