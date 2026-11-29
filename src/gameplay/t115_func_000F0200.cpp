#include "common.h"
struct Ent { s32 v; char pad[0x2C]; };
struct X150 { char pad[0x58]; };
struct S { char pad0[0x18]; void* m18; char pad1C[0x60 - 0x1C]; s32 m60; s32 m64; char pad68[0x150 - 0x68]; X150 m150; Ent e[3]; char pad238[0x5B0 - 0x238]; char m5B0[0x13C]; char m6EC[4]; };
extern "C" char D_0087F7B0[];
extern "C" s32 func_000EBA80(void* d);
extern "C" s32 func_000FD720(void* p);
extern "C" void func_000FD190(void* p);
extern "C" s32 func_000E77C0(void* d);
extern "C" s32 func_000EDE90(void* p);
extern "C" void func_00110B20(void* p, s32 v);
extern "C" void* func_001F7740();
extern "C" void* func_001F7960(void* p, s32 v);
extern "C" void func_001F7120(void* p);
extern "C" void func_0025A490(void* p, s32 v);
static inline void apply(S* s, s32 v) {
    if (s->m18) func_00110B20(s->m18, v);
    func_001F7120(func_001F7960(func_001F7740(), v));
    func_0025A490(s->m6EC, v);
    s->m60 = v;
    s->m64 = 0;
}
extern "C" void func_000F0200(S* s, s32 flag) {
    if (func_000EBA80(D_0087F7B0)) {
        if (func_000FD720(&s->m150)) func_000FD190(&s->m150);
        flag = 9;
        for (int i = 0; i < 3; i++) {
            s32* p = &s->e[i].v;
            s32 v = *p;
            if (v == func_000E77C0(D_0087F7B0)) continue;
            if (v < flag) flag = *p;
        }
        if (flag == 9) return;
        apply(s, flag);
    } else {
        if (func_000FD720(&s->m150)) {
            func_000FD190(&s->m150);
            return;
        }
        if (s->e[1].v == 9) return;
        s32 n = func_000E77C0(D_0087F7B0) + 1;
        if (func_000E77C0(D_0087F7B0) < 2 || n >= func_000EDE90(s->m5B0)) {
            if (!flag) return;
        }
        n = func_000E77C0(D_0087F7B0);
        for (int k = 0; k < 3; k++) {
            if (s->e[k].v < n) n = s->e[k].v;
        }
        if (flag && n == func_000E77C0(D_0087F7B0)) return;
        apply(s, n);
    }
}
