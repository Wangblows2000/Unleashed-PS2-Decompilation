#include "common.h"
class C1 { public: char pad[0x18]; virtual ~C1(); };
extern "C" C1* D_00872C58;
extern "C" u8 D_00872C5C;
extern "C" void func_000D51F0(void*, s32);
extern "C" void func_000D6700(void*);
extern "C" void func_000D1CA0() {
    C1* p = D_00872C58;
    if (p == 0) return;
    u8 f = D_00872C5C;
    if (f & 1) {
        void* s = *(void**)p;
        if (p) {
            delete p;
            D_00872C58 = 0;
        }
        if (s) func_000D51F0(s, 2);
        D_00872C5C &= 0xFE;
    } else if (f & 2) {
        void* s = *(void**)p;
        if (p) {
            delete p;
            D_00872C58 = 0;
        }
        if (s) func_000D6700(s);
        D_00872C5C &= 2;
    } else {
        D_00872C58 = 0;
    }
}
