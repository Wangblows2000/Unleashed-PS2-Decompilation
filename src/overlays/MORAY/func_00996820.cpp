#include "common.h"
struct V { virtual void v0(); virtual void v1(); };
struct T { u8 p0[0x174]; V unk174; u8 p1[0x190 - 0x178]; u8 unk190[4]; };
extern "C" void func_000DA190(void* p);
extern "C" void func_00996820(T* s) {
    func_000DA190(s->unk190);
    s->unk174.v1();
}
