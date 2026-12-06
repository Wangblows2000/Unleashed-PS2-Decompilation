#include "common.h"
class V { public: virtual s32 v0(void* p); };
struct P { char pad0[0x20]; char sub20[0x2C]; };
struct A : public P, public V { char pad1[0xAC - 0x50]; u8 flag; };
extern u8 D_00872D48;
extern s32 D_00872D4C;
extern char D_0087C790[];
extern "C" void func_000FAF80(void* p);
extern "C" void TObjCamera_BuildMessageTable(A* a, void* p);
extern "C" s32 func_0010C1A0(void* a, void* b, void* c);
extern "C" s32 func_000F3EA0(A* a, void* b) {
    if (!D_00872D48) {
        func_000FAF80(D_0087C790);
        TObjCamera_BuildMessageTable(a, D_0087C790);
        D_00872D48 = 1;
    }
    void* s0 = D_0087C790;
    if (!a->flag) {
        a->flag = 1;
        D_00872D4C = D_00872D4C + 1;
    }
    V* v = a;
    if (v) {
        if (v->v0(b)) return 1;
    }
    if (!func_0010C1A0(a->sub20, b, s0)) return 0;
    return 1;
}
