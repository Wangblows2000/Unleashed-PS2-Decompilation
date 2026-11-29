#include "common.h"
struct S {
    u8 pad[0x10E8];
    f32 f10E8;
    f32 f10EC;
    u8 pad2[0x10F4 - 0x10F0];
    u8 m10F4[0x28];
    u32 u111C;
    s32 i1120;
    s32 m1124;
};
extern "C" void* D_00872F48;
extern "C" s32 func_001E5490(S*);
extern "C" void func_001E55A0(S*);
extern "C" void* func_001ED970(void*);
extern "C" void func_0039ED10(void*, f32, s32);
extern "C" void func_001E5620(S*, f32);
extern "C" void* func_0067ECC8(void*, s32, u32);
extern "C" void func_001856E0(S*, s32);
extern "C" void func_001E54C0(S*, s32, void*, s32);
static inline void end3(S* s) {
    if (s->m1124 == 3) {
        func_001E55A0(s);
        func_0039ED10(func_001ED970(D_00872F48), 1000.0f, 1);
        func_001E5620(s, 10.0f);
        s->f10E8 = 0.0f;
        s->f10EC = 0.0f;
        s->f10EC = 10.0f;
    }
}
static inline void end2(S* s) {
    if (s->m1124 == 2) {
        if (s->u111C >= 2) {
            func_001E55A0(s);
            u32 n = s->u111C - 1;
            f32 v = 10.0f * (f32)n;
            func_0039ED10(func_001ED970(D_00872F48), 100.0f * v, n);
            func_001E5620(s, v);
        }
        s->u111C = 0;
        func_0067ECC8(s->m10F4, 0, 0x28);
        s->i1120 = 0;
        func_001856E0(s, 0x4C);
    }
}
extern "C" void func_001E4FE0(S* s, s32 mode, void* p, f32 t) {
    if (func_001E5490(s)) {
        if (s->m1124 != mode) {
            if (s->m1124 == 3) end3(s);
            if (s->m1124 == 2) end2(s);
        }
    }
    s->f10E8 = t;
    switch (mode) {
    case 3:
        func_001E54C0(s, mode, p, 1);
        break;
    case 2: {
        u32 n = ++s->u111C;
        if (n >= 2) func_001E54C0(s, mode, p, n - 1);
        func_001856E0(s, 0x4C);
        break;
    }
    }
}
