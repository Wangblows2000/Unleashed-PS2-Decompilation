#include "common.h"
struct S0036DCB0 { char pad[0xA00C]; s32 mode; };
struct G0036DCB0 { char pad[0x369C]; s32 a; s32 b; char pad2[0x3CC0 - 0x36A4]; s32 c; };
struct O0036DCB0 { char pad[0x2C]; s32 v; };
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_007604E8[];
extern "C" s32 D_007604EC[];
extern "C" s32 D_007604F4[];
extern "C" s32 D_007604F8[];
extern "C" O0036DCB0* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" O0036DCB0 D_00874500;
extern "C" char D_00890C18[];
extern "C" s32 func_00119AD0(void*);
extern "C" void func_0010D210(void*, s32);
extern "C" G0036DCB0* func_00420340(void);
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" void* func_003207B0(void);
extern "C" void func_00320790(void*, s32);

static inline void setMode(S0036DCB0* s, s32 m) {
    s->mode = m;
    switch (s->mode) {
    case 6:
        if (func_00420340()->c != 1 && D_007604E8[0] < 9 && D_007604EC[0] >= 8 && D_007604F4[0] <= 0 && D_007604F8[0] >= 0) {
            func_00420340()->a = 8;
            func_00420340()->b = 0;
        }
        break;
    }
}
static inline O0036DCB0* inst() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, D_00890C18);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return D_00872C08;
}
static inline void body(S0036DCB0* s) {
    func_0010D210(D_0087F7B0, 0x35);
    if (D_007604E8[0] < 1 && D_007604EC[0] >= 0 && D_007604F4[0] < 0x11 && D_007604F8[0] >= 0x10) {
        func_00420340()->a = 0;
        func_00420340()->b = 0x10;
    }
    setMode(s, 4);
    inst()->v = 0xF;
    if (func_003207B0()) {
        func_00320790(func_003207B0(), 0xF);
    }
}

extern "C" s32 func_0036DCB0(S0036DCB0* s, void* L) {
    if (func_00119AD0(L) == 3) {
        body(s);
        return 0;
    }
    body(s);
    return 0;
}
