#include "common.h"
struct N { u8 unk0[0x14]; s32 unk14; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(s32 a); u8 unk4[0x18]; };
struct O { u8 unk0[0x4B0]; u8 unk4B0[0xF0]; Obj o5A0; u8 unk5BC[0xA38 - 0x5BC]; u8 unkA38[0x10]; };
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_0020EE60(void*, void*, s32);
extern "C" void func_00984B80(O* s, void* a) {
    s->o5A0.v2(func_000FDA10(func_000FDA10(a, 0), 0)->unk14);
    func_000DA520(s->unk4B0, &s->o5A0, func_000FDA10(a, 1));
    func_0020EE60(s->unkA38, &s->o5A0, func_000FDA10(func_000FDA10(a, 2), 0x12)->unk14);
}
