#include "common.h"
struct Cnt {
    long use;
    long weak;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
};
struct SP { void* px; Cnt* pi; };
struct Obj {
    char pad0[4];
    u8 flag;
    char pad1[3];
    u32 n;
    char vec[4];
    u32 cnt;
    int base;
};
extern "C" int func_002FCD20(int*);
extern "C" void CFontConverseGroup_ReadFromStream(SP*, int*);
extern "C" void func_002FEA20(void*, int, int, SP*);
extern "C" void func_002FDC40(Obj* o, int k) {
    int x = k;
    int t = func_002FCD20(&x) ;
    x = x + t;
    o->n = func_002FCD20(&x);
    for (u32 i = 0; i < o->n; i++) {
        SP sp;
        CFontConverseGroup_ReadFromStream(&sp, &x);
        int j = o->cnt << 3;
        func_002FEA20(o->vec, o->base + j, 1, &sp);
        Cnt* c = sp.pi;
        if (c) {
            if (--c->use == 0) {
                c->dispose();
                if (--c->weak == 0) c->destroy();
            }
        }
    }
    o->flag = 1;
}
