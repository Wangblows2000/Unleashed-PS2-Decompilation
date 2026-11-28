#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct Y { virtual ~Y() {} };
struct S { u8 p0[0x110C]; RC* w110C; Y* w1110; Y* w1114; };
extern "C" void* D_00872F48;
extern "C" void func_001ECFC0(void*, Y*);
extern "C" void func_005F4340(Y*);
extern "C" void func_00986F40(S* s) {
    if (s->w110C) {
        RC* p = s->w110C;
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) delete p;
        }
        s->w110C = 0;
    }
    if (s->w1114) {
        func_001ECFC0(D_00872F48, s->w1114);
        if (s->w1114) {
            delete s->w1114;
            s->w1114 = 0;
        }
    }
    if (s->w1110) func_005F4340(s->w1110);
}
