#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class UnkVirt_004CDC00 { public: virtual void v0(); virtual void v1(f32); };
extern "C" char* D_00872F48;
extern "C" C_0084A2C0 func_000ED2F0(void*, void*);
extern "C" f32 func_001F93A0(const C_0084A2C0&);
extern "C" void func_001F9D70(void*, void*);
extern "C" void* func_001090D0(void*, s32);
extern "C" void func_002152F0(void*, void*);
extern "C" void* func_00109540(void*, s32);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_00461CC0(void*);
struct S { char pad[0xC0]; char c0[0xF0]; f32 r; char p1b4[0x1F0 - 0x1B4]; UnkVirt_004CDC00 o; char p1f4[0x210 - 0x1F4]; char x210[0x20]; char x230[4]; };
extern "C" void func_004CDC00(S* s, f32 f) {
    if (!(s->r < 0.0f)) {
        f32 d = func_001F93A0(func_000ED2F0(D_00872F48 + 0xD0, s->x210));
        if (!(d < s->r)) return;
    }
    s->o.v1(f);
    func_001F9D70(s->c0, s->x230);
    func_002152F0(func_001090D0(s, 0), s->c0);
    func_001FE260(func_00109540(s, 0), s->c0);
    func_00461CC0(s);
}
