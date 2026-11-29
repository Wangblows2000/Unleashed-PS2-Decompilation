#include "common.h"
class Rc { public: virtual ~Rc(); char pad[0xC]; int rc; };
class Reg { public: virtual void v0(); virtual void v1(); virtual void v2(void* a, void* b); };
typedef void* (*AllocFn)(int, int);
extern "C" AllocFn D_008711D8;
extern "C" Reg* D_00872F58;
extern "C" void* func_0054FA20(void*);
extern "C" void* func_00551EB0(void*, void*, int);
extern "C" void func_00557B80(void*, void*, void*, int);
extern "C" void func_001F0C50();
extern "C" void* func_000D6550(void*, int, int, int);
struct O { void* a; void* b; void* c; void* d; };
extern "C" void func_001F0C60(O* o, void* p) {
    void* m = D_008711D8(0xD48, 0x10);
    if (m) m = func_0054FA20(m);
    o->b = m;
    void* n = D_008711D8(0x314, 0x10);
    if (n) n = func_00551EB0(n, o->b, 0x10);
    o->a = n;
    func_00557B80(o->b, o->a, (void*)func_001F0C50, 0);
    Rc* r = (Rc*)o->b;
    if (--r->rc == 0) delete r;
    o->d = func_000D6550(p, 0, 0, 0);
    D_00872F58->v2(o->d, p);
}
