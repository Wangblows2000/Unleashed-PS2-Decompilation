#include "common.h"
struct N { u8 unk0[0x14]; s32 unk14; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(s32 a); u8 unk4[0x18]; };
struct O { u8 unk0[0x174]; Obj o174; u8 unk190[0x10]; };
extern "C" void* func_001F7C90(s32, s32);
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_009967A0(O* s) {
    void* r = func_001F7C90(1, 0x23);
    s->o174.v2(func_000FDA10(func_000FDA10(r, 0), 1)->unk14);
    func_000DA520(s->unk190, &s->o174, func_000FDA10(r, 1));
}
