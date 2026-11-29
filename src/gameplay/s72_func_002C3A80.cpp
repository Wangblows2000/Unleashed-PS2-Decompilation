#include "common.h"
class UnkVirt_002C3A80 { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(s8); virtual void v19(); virtual void v20(s8); };
extern "C" UnkVirt_002C3A80* func_002C3480(void*);
extern "C" void func_002C38B0(void*, int, int);
extern "C" void func_006819D8(void*, void*);
extern char D_007CE650[];
struct T { char p0[0x20]; s8 b20; char p1[3]; int f24; char p2[0x150 - 0x28]; int f150; };
extern "C" void func_002C3A80(T* t, int a) {
    if (!a) {
        if (t->f24 & 0x20) { t->f24 &= ~0x40; return; }
    }
    UnkVirt_002C3A80* o = func_002C3480(t);
    if (o) { o->v18(t->b20); o->v20(t->b20); }
    func_002C38B0(t, 1, 0);
    int v = t->f24 & ~0x100;
    t->f24 = v;
    t->f24 = v & ~0x400;
    func_006819D8((char*)t + 0x194, D_007CE650);
    t->f150 = -1;
}
