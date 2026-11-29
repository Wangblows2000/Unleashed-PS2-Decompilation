#include "common.h"
extern "C" void* func_00164070(f32 a);
extern "C" void func_000DCC90(void* p, void* s);
extern "C" char* func_001761D0(void* p, void* s);
extern "C" void func_000D2760(void* p, int f);
extern "C" void func_00186E10(void* a, void* b, void* c, int d, f32 e, f32 f, int g);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" char D_007B7998[];
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084ACF0 { public: virtual ~C_0084ACF0() {} };
class C_0084BCC0 : public C_0084ACF0 { public: u8 b; C_0084BCC0(char* p) { b = *(u8*)(p + 0xB0); } virtual ~C_0084BCC0() {} };
struct Loc { char d[0x10]; Loc(void* s) { func_000DCC90(this, s); } };
class Old { public: virtual ~Old() {} };
extern "C" void func_001B9BB0(char* self, void* a1, void* a2, f32 f) {
    void* r = func_00164070(f);
    Loc l(D_007B7998);
    Old** s0 = (Old**)(func_001761D0(self + 0x28, &l) + 0xC);
    C_0084BCC0* n = new C_0084BCC0(self);
    Old* o = *s0;
    *s0 = (Old*)n;
    delete o;
    func_000D2760(&l, -1);
    func_00186E10(r, a1, a2, 1, f, f, 0);
}
