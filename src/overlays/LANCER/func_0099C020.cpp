#include "common.h"
struct N { u8 unk0[0x14]; s32 unk14; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(s32 a); u8 unk4[0xCC]; };
struct O { u8 unk0[0xD0]; Obj oD0; u8 unk1A0[0x210 - 0x1A0]; u8 unk210[0x10]; };
extern "C" void* func_001F7D60(s32);
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_0099C020(O* s) {
    void* r = func_001F7D60(0x2D);
    s->oD0.v2(func_000FDA10(func_000FDA10(r, 0), 0)->unk14);
    func_000DA520(s->unk210, &s->oD0, func_000FDA10(r, 1));
}
