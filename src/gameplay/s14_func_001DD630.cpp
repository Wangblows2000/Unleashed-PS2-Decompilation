#include "common.h"
extern "C" void func_001F9760(void*, void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(void* s) { func_001F9760(this, s); } CVector() {} };
struct S14Self { char pad[0x290]; char f290[0x10]; char pad2[0xE20 - 0x2A0]; s32 fE20; };
extern "C" s32 func_00184920(void*);
extern "C" void func_00183060(void*, void*);
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_001DD630(S14Self* self, void* a) {
    CVector v(self->f290);
    func_00183060(self, a);
    if (func_00184920(self) && self->fE20) {
        func_000DB420(self->f290, &v);
    }
}
