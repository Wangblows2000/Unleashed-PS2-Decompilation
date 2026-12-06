#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
extern "C" f32 func_00238B10(void* a, void* b, f32 f);
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_00238560(void* a, f32 f, CVector* v);
extern "C" CVector func_000ED2F0(CVector* v, void* p);
extern "C" f32 func_001F93A0(CVector* v);
extern "C" void func_00231650(char* self, char* o) {
    f32 t = func_00238B10(*(void**)(self + 0x124), o + 0x10, 1.0f);
    CVector a;
    func_001F94C0(&a);
    func_00238560(*(void**)(self + 0x124), t, &a);
    *(f32*)(o + 0x24) = t;
    CVector b = func_000ED2F0(&a, o + 0x10);
    *(f32*)(o + 0x20) = func_001F93A0(&b);
}
