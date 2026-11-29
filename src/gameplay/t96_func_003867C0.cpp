#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" f32 D_008709B4;
extern "C" char* func_00164070(void*);
extern "C" char* func_002EDED0();
extern "C" V func_0016F6D0(const void*, f32);
extern "C" V func_0016F6F0(const V&, f32);
extern "C" V func_000DB420(void*, const void*);
extern "C" V func_000ED2F0(const void*, const void*);
extern "C" V func_000ED300(const void*, const void*);
extern "C" f32 func_001F93A0(V);
static inline f32 len(const V& v) { return func_001F93A0(v); }
struct S { char pad[0x5C]; s32 f5C; f32 f60; char pad64[0xC]; char f70[0x20]; char f90[0x10]; char fA0[0x10]; f32 fB0; s32 fB4; };
extern "C" void func_003867C0(S* s) {
    char* p = func_00164070(s);
    s->f5C = 0;
    s->f60 = *(f32*)(func_002EDED0() + 0xC);
    func_000DB420(s->f70, &func_0016F6D0(p + 0xA50, 5.0f));
    s->fB4 = 0;
    func_000DB420(s->f90, p + 0x520);
    f32 d = func_001F93A0(V(func_000ED2F0(s->f70, s->f90))) / s->f60 / D_008709B4;
    s->fB0 = d;
    func_000DB420(s->fA0, &func_000ED300(&func_0016F6F0(func_000ED300(s->f90, s->f70), 2.0f), &V(0.0f, 3.0f, 0.0f)));
    *(s32*)(p + 0xA14) = 1;
}
