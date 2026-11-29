#include "common.h"
struct S { char pad[0x114]; void* res; char pad2[0x37C - 0x118]; void* st; };
extern "C" s32 func_001788D0(void* p, s32 k);
extern "C" s32 func_00167510(void* p, void** h, f32* sc, s32 k);
extern "C" f32 func_00167660(void* h);
extern "C" f32 func_0067AFC8(f32 x);
extern "C" f32 func_001F9300(void* a, void* b);
extern "C" f32 D_00872E4C;
extern "C" bool func_0018D640(S* s, void* a, void* b) {
    if (func_001788D0(s->st, 15)) return true;
    void* h;
    f32 sc;
    f32 v;
    if (func_00167510(s->res, &h, &sc, 0x5C)) {
        v = sc * func_00167660(h);
    } else {
        v = D_00872E4C;
    }
    f32 c = func_0067AFC8(0.017453289f * v);
    if (func_001F9300(a, b) >= c) return true;
    return false;
}
