#include "common.h"
struct V { virtual void v0(); virtual void v1(); };
struct T { u8 p0[0x840]; V unk840; u8 p1[0x994 - 0x844]; u8 unk994[0x5A40 - 0x994]; V unk5A40; };
extern "C" void func_0020EF00(void* p);
extern "C" void func_00987D60(T* s) {
    s->unk840.v1();
    s->unk5A40.v1();
    func_0020EF00(s->unk994);
}
