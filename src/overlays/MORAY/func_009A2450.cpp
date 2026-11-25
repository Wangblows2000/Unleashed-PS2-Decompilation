#include "common.h"
struct V { virtual void v0(); virtual void v1(); };
struct T { u8 p0[0x1B0]; V unk1B0; u8 p1[0x1CC - 0x1B4]; V unk1CC; u8 p2[0x1E8 - 0x1D0]; V unk1E8; u8 p3[0x204 - 0x1EC]; u8 unk204[4]; };
extern "C" void func_000DA190(void* p);
extern "C" void func_009A2450(T* s) {
    func_000DA190(s->unk204);
    s->unk1E8.v1();
    s->unk1CC.v1();
    s->unk1B0.v1();
}
