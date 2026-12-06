#include "common.h"
extern "C" u8 D_0084A720[];
extern "C" u8 D_008536B0[];
extern "C" u8 D_0084A6B0[];
extern "C" u8 D_0084A6A0[];
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_000FD090(void* p);
extern "C" void func_000FD0C0(void* p, s32 f);
extern "C" void func_000D15C0(void* e);
extern "C" void func_000E9D30(void* pn, void* a, void* b);
struct Cnt {
    s64 use;
    s64 weak;
    void* vt;
    u32 pad;
    void* px;
};
struct SP {
    void* px;
    Cnt* pn;
};
struct Exc {
    void* vt;
};
struct Obj {
    s32 w0;
    SP sp;
    s32 wC;
    s32 w10;
    s32 w14;
};
extern "C" Obj* func_002E1BE0(Obj* self, s32 a) {
    self->w0 = a;
    void* p = func_000D6BD0(0x2C);
    if (p) {
        p = func_000FD090(p);
    }
    SP* sp = &self->sp;
    sp->px = p;
    sp->pn = 0;
    Cnt* c = (Cnt*)func_000D6BD0(0x20);
    if (c) {
        c->vt = D_0084A720;
        c->use = 1;
        c->weak = 1;
        c->vt = D_008536B0;
        c->px = p;
    }
    sp->pn = c;
    if (c == 0) {
        func_000FD0C0(p, 1);
        Exc e;
        e.vt = D_0084A6B0;
        func_000D15C0(&e);
        e.vt = D_0084A6A0;
    }
    func_000E9D30(&sp->pn, p, p);
    self->wC = 0;
    self->w10 = 0;
    self->w14 = 0;
    return self;
}
