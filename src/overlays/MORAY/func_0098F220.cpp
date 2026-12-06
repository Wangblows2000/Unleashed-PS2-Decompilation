#include "common.h"
struct X { u8 p[0xF0]; void* wF0; };
struct S { u8 p0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[4]; u8 p1[0x594 - 0x4D4]; X* w594; u8 p2[0xA10 - 0x598]; s32 wA10; u8 p3[0xEC0 - 0xA14]; X* wEC0; u8 p4[0x1020 - 0xEC4]; u8 u1020[0x18]; u8 u1038[4]; };
extern "C" void func_0029BBF0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9880(void*, void*, u32, s32, s32);
extern "C" void func_0029BC40(void*);
extern "C" s32 func_0039CC90(void*);
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" void BossMoray_vfunc05_MORAY(S* s) {
    func_0029BBF0(s->u1038);
    func_000D9530(s->u4B0);
    func_000D9880(s->u4D0, s->w594, 0x80000000, 0, 1);
    func_0029BC40(s->u1038);
    if (s->wA10 == 1) {
        func_000D9530(s->u1020);
        if (s->w594 && s->wEC0) {
            void* a = s->w594->wF0;
            void* b = s->wEC0->wF0;
            func_0039CC90(s->w594);
            s32 n = func_0039CC90(s->wEC0);
            if (a && b) func_0067EB10(b, a, n * 48);
        }
        func_000D9880(s->u4D0, s->wEC0, 0x80000000, 0, 1);
    }
}
