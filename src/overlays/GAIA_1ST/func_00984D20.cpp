#include "common.h"
struct V { virtual void v0(); virtual void v1(); };
struct T { u8 p0[0x4B0]; u8 unk4B0[0x5A0 - 0x4B0]; V unk5A0; u8 p1[0xA38 - 0x5A4]; u8 unkA38[4]; };
extern "C" void func_000DA190(void* p);
extern "C" void func_0020EF00(void* p);
extern "C" void func_00984D20(T* s) {
    s->unk5A0.v1();
    func_000DA190(s->unk4B0);
    func_0020EF00(s->unkA38);
}
