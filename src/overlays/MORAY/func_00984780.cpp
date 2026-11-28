#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct W { virtual ~W() {} };
struct S { u8 p0[0xBB0]; RC* rc; void* y[5]; W* w[5]; };
extern void* D_00872F48;
extern "C" void func_001ECFC0(void*, W*);
extern "C" void func_005F4340(void*);
extern "C" void func_00984780(S* s) {
    for (u32 i = 0; i < 5; i++) {
        if (s->w[i] != 0) {
            func_001ECFC0(D_00872F48, s->w[i]);
            if (s->w[i] != 0) {
                delete s->w[i];
                s->w[i] = 0;
            }
        }
        if (s->y[i] != 0) {
            func_005F4340(s->y[i]);
            s->y[i] = 0;
        }
    }
    if (s->rc) {
        RC* p = s->rc;
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) delete p;
        }
        s->rc = 0;
    }
}
