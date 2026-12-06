#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
class UnkVirt_004CFCF0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a); };
extern "C" UnkVirt_004CFCF0* func_00109970(void*, int);
extern "C" int func_001099E0(void*, int);
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, CVector*);
extern "C" CVector func_000DB420(void*, const CVector&);
extern "C" void func_004CFE60(void*, f32);
extern "C" void func_004CFCF0(char* self, f32 f) {
    func_00109970(self, 0)->v3(*(int*)(self + 0x214));
    func_00109970(self, 1)->v3(*(int*)(self + 0x214));
    if (func_001099E0(self, 1)) {
        (*(UnkVirt_004CFCF0**)(self + 0x218) = func_00109970(self, 1))->v3(*(int*)(self + 0x204));
    } else {
        (*(UnkVirt_004CFCF0**)(self + 0x218) = func_00109970(self, 0))->v3(*(int*)(self + 0x200));
    }
    {
        CVector t = func_001F9D00(self + 0xC0);
        func_001F80F0(self, &t);
    }
    func_000DB420(self + 0x230, CVector(0.0f, 1.0f, 0.0f));
    func_000DB420(self + 0x240, CVector(0.0f, 0.0f, 0.0f));
    (*(u8*)(self + 0x1E1))++;
    func_004CFE60(self, f);
}
