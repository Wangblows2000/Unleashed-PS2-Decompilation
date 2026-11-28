#include "common.h"
// Reset of a pending state: if the global manager has a handle and byte +0xC0 is set, clear it (calling a handler when
// func_0018A450 reports false) and zero two words. TENTATIVE names.
extern "C" void* func_00170A40();
extern "C" int func_0018A450(void* p);
extern "C" void func_002987E0(void* o, int a, int b);
struct G { u8 pad[0x6F8]; void* o; };
extern "C" G* D_00872CE8;
extern "C" void func_0043F4C0(u8* self) {
    void* p = func_00170A40();
    void* o = D_00872CE8->o;
    if (o) {
        if (self[0xC0]) {
            if (!func_0018A450(p)) func_002987E0(o, 2, 0);
            self[0xC0] = 0;
            *(u32*)(self + 0x260) = 0;
            *(u32*)(self + 0x264) = 0;
        }
    }
}
