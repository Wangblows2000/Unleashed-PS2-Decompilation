#include "common.h"
struct H7S {
    u8 a;
    u8 b;
    u8 pad[2];
    u8* p;
};
extern "C" void func_002B05C0(H7S* s) {
    if (s->a == 0) {
        return;
    }
    if (s->b != 0) {
        s->p[0x23] = 1;
    }
    u8* q = s->p;
    if (q + 0xD0 != 0) {
        *(u32*)(q + 0xEC) = *(u32*)(q + 0xEC) | 8;
    }
    s->a = 0;
    s->b = 0;
}
