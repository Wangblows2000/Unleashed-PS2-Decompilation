#include "common.h"
struct Mg { char p0[0x28]; s32 x28; s32 Is(s32 k) { s32 r = x28 == k; return r; } };
extern "C" {
extern Mg* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_00897DC0[];
extern u8 D_0087230C;
extern char D_007FC3B0[];
void func_000D0230(void* p);
void func_000D02D0(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
int func_00216E60(char*);
int func_002173B0(char*, char*);
f32 func_0067B168();
void func_002184A0(char*, f32, f32, f32);
}
static inline Mg* Mgr() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00897DC0);
            D_00872C04 = 1;
        }
        D_00872C08 = (Mg*)D_00874500;
    }
    return D_00872C08;
}
static inline bool Flag(char* s) {
    if (func_00216E60(*(char**)(s + 0x50) + 0x38) && (*(u8*)(*(char**)(s + 0x50) + 4) & 1)) return true;
    return false;
}
extern "C" void func_00463600(char* s) {
    if (!Mgr()->Is(4)) return;
    if (Mgr()->Is(6) && D_0087230C) return;
    if (Mgr()->Is(0x1A) && D_0087230C) return;
    if (Mgr()->Is(0x13) && D_0087230C) return;
    if (!Flag(s)) {
        if (func_002173B0(*(char**)(s + 0x50) + 0x38, D_007FC3B0)) return;
    }
    if (func_00216E60(*(char**)(s + 0x50) + 0x38)) {
        func_002184A0(*(char**)(s + 0x50) + 0x38, 1.17549435e-38f, 3.4028234663852886e+38f, func_0067B168());
    }
}
