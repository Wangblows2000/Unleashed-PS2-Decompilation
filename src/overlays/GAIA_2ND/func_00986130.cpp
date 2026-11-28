#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct S { u8 p0[0xB30]; RC* a[7]; u8 p1[0x1024 - 0xB4C]; RC* b[3]; };
extern "C" void func_00986130(S* s) {
    for (u32 i = 0; i < 7; i++) {
        if (s->a[i]) {
            RC* p = s->a[i];
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) delete p;
            }
            s->a[i] = 0;
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (s->b[i]) {
            RC* p = s->b[i];
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) delete p;
            }
            s->b[i] = 0;
        }
    }
}
