#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void v1(); virtual void v2(); };
struct SC {
  Cnt* c;
  SC() {}
  SC(const SC& o) : c(o.c) { if (c) c->use++; }
  ~SC() { Cnt* x = c; if (x) { if (--x->use == 0) { x->v1(); if (--x->weak == 0) x->v2(); } } }
};
struct SP {
  void* p; SC sc;
  SP() {}
  SP(const SP& o) : p(o.p), sc(o.sc) {}
};
extern "C" void func_000DCC90(void* self, const char* s);
extern "C" void func_000D2760(void* self, s32 flags);
struct Str {
    u32 u[3];
    Str(const char* s) { func_000DCC90(this, s); }
    ~Str() { func_000D2760(this, -1); }
};
extern const char* D_008728E0;
struct A { char pad[0x14]; u8 b14; };
struct T { char pad[0x70]; char f70[0x1C]; s32 f8C; };
extern "C" void* func_00164070();
extern "C" SP func_0016EA40(void*, const Str&);
extern "C" SP func_001928C0(const SP&);
extern "C" void func_00695590(void*, void*, s32, u8);
extern "C" SP func_00163F80(T*, f32, SP);
extern "C" s32 func_006949C0(T* s, A* a) {
    void* m = func_00164070();
    SP p = func_001928C0(func_0016EA40(m, Str(D_008728E0)));
    func_00695590(p.p, s->f70, s->f8C, a->b14);
    func_00163F80(s, 0.0f, p);
    return 1;
}
