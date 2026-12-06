#include "common.h"
struct V { char b[16]; } __attribute__((aligned(16)));
class UnkVirt_0041D980 { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(void*); };
extern "C" char* D_00873668;
extern "C" void* func_001FE7A0(void*, int, int);
extern "C" void* Bitset128_ConstructWithBit(void*, int);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void func_00108E40(void*, int, f32, f32, f32);
extern "C" UnkVirt_0041D980* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" f32 D_00870050;
extern "C" void func_0041D980(char* self) {
    V a, b;
    void* s1 = func_001FE7A0(&a, 0x21, 0x22);
    s1 = func_001FEE70(s1, Bitset128_ConstructWithBit(&b, 0xB));
    func_00108E40(self, *(int*)(D_00873668 + 0x1D4), 1.0f, 0.5f, D_00870050);
    func_001090D0(self, 0)->s3(s1);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
