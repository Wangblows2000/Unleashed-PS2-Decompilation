#include "common.h"
struct G { char pad[0x5B0]; char r[1]; };
struct T { char p0[0x28]; u8 out; u8 en; char p1[0x34-0x2A]; u16 h; char p2[0x3C-0x36]; s32 a; s32 d; u8* dst; char p3[0x4C-0x48]; s32 e; };
extern G* D_00872CE8;
extern "C" u8 func_00115D70(void* r, s32 a, s32 b, s32 c);
extern "C" void func_00112D70(T* t) {
    if (t->en) {
        s32 c = t->h; if (t->d >= 0) c = 0;
        t->out = func_00115D70(D_00872CE8->r, t->e, t->a, c);
    } else {
        t->out = 1;
    }
    if (t->dst) *t->dst = t->out;
}
