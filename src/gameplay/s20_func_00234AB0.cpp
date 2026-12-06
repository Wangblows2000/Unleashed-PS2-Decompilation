#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_00238560(void* a, f32 f, CVector* v);
extern "C" CVector func_000DB420(char* p, CVector* v);
extern "C" void func_00234AB0(char* self, char* o) {
    CVector a;
    func_001F94C0(&a);
    func_00238560(*(void**)(self + 0x120), *(f32*)(o + 0x10) / (*(f32*)(self + 0x1C0) * *(f32*)(self + 0x1C4)), &a);
    func_000DB420(o + 0x20, &a);
}
