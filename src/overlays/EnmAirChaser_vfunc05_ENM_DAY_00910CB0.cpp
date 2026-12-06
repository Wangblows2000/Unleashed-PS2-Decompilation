#include "common.h"
struct M910CB0 { u8 b[0x40]; };
struct R910CB0 { u8 p0[0x50]; s32 u50; };
struct S910CB0 {
    u8 p0[0x4B0];
    u8 u4B0[0x20];
    u8 u4D0[0x594 - 0x4D0];
    void* u594;
    u8 p598[0xA9C - 0x598];
    u8 uA9C[4];
    s32 uAA0;
    u8 pAA4[0xAB0 - 0xAA4];
    u8 uAB0[0xD14 - 0xAB0];
    u8 uD14[4];
};
extern "C" s32 D_0087F7BC[];
inline bool isCur(R910CB0* r, s32 k) { return r->u50 == k; }
extern "C" R910CB0* func_001F8060(void);
extern "C" void func_00388EE0(void* p);
extern "C" void func_0029BBF0(void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_001FA490(M910CB0* d, const void* s);
extern "C" void func_001FA090(M910CB0* m, f32 x, f32 y, f32 z);
extern "C" void func_000D9880(M910CB0* m, void* a, u32 b, s32 c, s32 d);
extern "C" void func_0029BC40(void* p);
extern "C" void func_002F39F0(void* p);
extern "C" void EnmAirChaser_vfunc05_ENM_DAY(S910CB0* s) {
    if (s->uAA0 == 0) return;
    if (!isCur(func_001F8060(), D_0087F7BC[0])) return;
    func_00388EE0(s->uD14);
    func_0029BBF0(s->uAB0);
    func_000D9530(s->u4B0);
    M910CB0 m;
    func_001FA490(&m, s->u4D0);
    func_001FA090(&m, 2.0f, 2.0f, 2.0f);
    func_000D9880(&m, s->u594, 0x80000000, 0, 1);
    func_0029BC40(s->uAB0);
    func_002F39F0(s->uA9C);
}
