#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class Cnt { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SP {
    void* p; Cnt* volatile c;
    SP() {}
    SP(const SP& o) : p(o.p) { Cnt* t = o.c; c = t; if (t) ++c->use; }
    ~SP() { Cnt* s = c; if (s) { if (--s->use == 0) { s->dispose(); if (--s->weak == 0) s->destroy(); } } }
};
extern void* D_00872F48;
extern "C" char D_007F6090[];
extern "C" void* func_001ED750(void*, int, int);
extern "C" C_0084A2C0 func_001F9D00(const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F9C80(char*);
extern "C" C_0084A2C0 func_001F9CF0(char*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" SP func_00400DB0(const C_0084A2C0&, const C_0084A2C0&, const f32&, const C_0084A2C0&, const f32&, const bool&, const u32&);
extern "C" void func_0010BD30(void*, char*, int, void*, f32, SP);
extern "C" void func_003FFEA0(char* t) {
    void* s0 = func_001ED750(D_00872F48, 0, 0);
    C_0084A2C0 a = func_001F9D00(*(C_0084A2C0*)(t + 0xC0));
    C_0084A2C0 b = func_0016F6D0(func_001F9C80(t + 0xC0), *(f32*)(t + 0x1A0));
    C_0084A2C0 c = func_0016F6D0(func_001F9CF0(t + 0xC0), *(f32*)(t + 0x1A8));
    bool fl = *(u32*)(t + 0x1B0) != 0;
    u32 u = *(u32*)(t + 0x1B4);
    SP sp = func_00400DB0(a, b, *(f32*)(t + 0x1A4), c, *(f32*)(t + 0x1AC), fl, u);
    func_0010BD30(t + 0x20, D_007F6090, 0x1EB, s0, 0.0f, sp);
}
