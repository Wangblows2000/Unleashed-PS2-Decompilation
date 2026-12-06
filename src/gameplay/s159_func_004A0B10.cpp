#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0*);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct Obj { int a; u16 flags; };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_001F9C80(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" Obj* func_000D6BD0(int);
extern "C" Obj* GimRing_Construct2(Obj*, C_0084A2C0*, int);
extern "C" void func_004A0B10(char* self, f32 dt) {
    C_0084A2C0 vb;
    for (unsigned i = 0; i < *(unsigned*)(self + 0x19C); i++) {
        Obj** pp = (Obj**)(self + 0x1A8 + i * 4);
        if (*pp) {
            if ((*pp)->flags & 1) *pp = 0;
        }
    }
    f32 t = *(f32*)(self + 0x5A8) + dt;
    *(f32*)(self + 0x5A8) = t;
    if (!(t < *(f32*)(self + 0x1A4))) {
        *(f32*)(self + 0x5A8) = 0;
        for (unsigned i = 0; i < *(unsigned*)(self + 0x19C); i++) {
            Obj** pp = (Obj**)(self + 0x1A8 + i * 4);
            if (!*pp) {
                func_000DB420(vb, func_000ED300(func_001F9D00(self + 0xC0), func_0016F6D0(func_001F93C0(func_001F9C80(self + 0xC0)), (f32)(int)i * *(f32*)(self + 0x1A0))));
                Obj* p = func_000D6BD0(0x1B0);
                if (p) p = GimRing_Construct2(p, &vb, 0);
                *pp = p;
            }
        }
    }
}
