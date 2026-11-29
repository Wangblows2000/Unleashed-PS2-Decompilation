#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP { void* px; SC pn; };
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, int);
struct T { int a, b, c; T(void* d) { func_000DCC90(this, d); } ~T() { func_000D2760(this, -1); } };
extern "C" void* D_008710A0;
extern "C" C_0084A2C0 func_001F93C0(const void*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED2F0(const void*, const C_0084A2C0&);
extern "C" void func_0016DE50(void*, const C_0084A2C0&);
extern "C" SP func_0016EA40(void*, const T&);
extern "C" void func_001B78A0(void*, void*, void*, void*, f32, int, f32, int);
extern "C" void func_0016E770(void*, SP);
extern "C" void func_001DD9C0(void* self, void* a, void* b, void* c, void* d, int e, int g, f32 x, f32 y) {
    func_0016DE50(self, func_000ED2F0(b, func_0016F6D0(func_001F93C0(d), 0.4f)));
    SP s = func_0016EA40(self, T(D_008710A0));
    func_001B78A0(s.px, a, c, d, x, e, y, g);
    func_0016E770(self, s);
}
