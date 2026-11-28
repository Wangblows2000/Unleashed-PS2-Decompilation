#include "common.h"
struct H7S {
    u8 a;
    u8 b;
    u8 pad[2];
    u8* p;
};
extern "C" void func_002B0830(H7S* s, s32 flag) {
    if (s->a == 0) {
        return;
    }
    u8* p = s->p;
    if (flag != 0) {
        p[0x21] = (u8)(p[0x21] | 2);
    } else {
        p[0x21] = (u8)(p[0x21] & 0xFD);
    }
}
