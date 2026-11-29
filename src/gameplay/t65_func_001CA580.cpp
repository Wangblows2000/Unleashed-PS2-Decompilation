#include "common.h"
struct E { s32 r; char pad4[0xC]; char m[0x40]; s32 a; s32 b; u8 on; char pad[0x60 - 0x59]; };
struct O { char pad[0x3C0]; E e[1]; };
extern "C" s32 func_0016C050(O* o, s32 a, s32 b, s32 c, void* m);
extern "C" void func_0023B070(O* o, s32 r, u8 f);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001CA580(O* o, s32 i, s32 a, s32 b, s32 c, void* m, s32 f) {
    s32 r = func_0016C050(o, a, b, c, m);
    func_0023B070(o, r, f);
    o->e[i].r = r;
    func_001FA490(o->e[i].m, m);
    o->e[i].a = b;
    o->e[i].b = c;
    o->e[i].on = 1;
}
