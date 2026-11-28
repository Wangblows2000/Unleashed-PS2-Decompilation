#include "common.h"
class D { public: virtual ~D(); };
struct O { D* d; char p0[8]; unsigned a:1; unsigned b:7; unsigned c:8; unsigned r:16; s32 f10; u8* p14; };
extern "C" void func_00216E70(O* o) {
    if (o->d) { delete o->d; o->d = 0; }
    if (!(*(u32*)((char*)o + 0xC) & 1)) {
        o->c = 0;
        o->b = 0;
    } else {
        *o->p14 = 0;
        o->f10 = 0;
    }
}
