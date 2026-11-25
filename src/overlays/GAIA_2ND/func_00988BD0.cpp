#include "common.h"
struct T { u8 p0[0x5A40]; u8 unk5A40[0x150]; u32 unk5B90; };
extern "C" void func_0039C9E0(void* p);
extern "C" void func_00988BD0(T* s, u32 v) {
    s->unk5B90 = v;
    func_0039C9E0(s->unk5A40);
}
