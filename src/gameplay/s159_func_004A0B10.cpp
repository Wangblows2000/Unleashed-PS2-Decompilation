#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector*);
class CVector {
public:
    char pad[0xC];
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
struct Obj { int a; u16 flags; };
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_001F9C80(void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_000DB420(const CVector&, const CVector&);
extern "C" Obj* func_000D6BD0(int);
extern "C" Obj* GimRing_Construct2(Obj*, CVector*, int);
extern "C" void func_004A0B10(char* self, f32 dt) {
    CVector vb;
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
