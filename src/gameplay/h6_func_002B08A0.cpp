#include "common.h"
struct H7T {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad;
    u8* p;
};
extern "C" void func_00242E40(u8* p, H7T* s);
extern "C" void func_002B08A0(H7T* s) {
    if (s->p != 0) {
        func_00242E40(s->p, s);
        *(u16*)(s->p + 4) = (u16)(*(u16*)(s->p + 4) | 1);
    }
    s->b0 = 0;
    s->b1 = 0;
    s->p = 0;
    s->b2 = 0;
}
