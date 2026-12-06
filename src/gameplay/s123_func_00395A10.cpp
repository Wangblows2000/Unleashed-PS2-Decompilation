#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890E60[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
class UnkVirt_00395A10 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a); };
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002AF780(void* a, int b, void* c, int d, int e);
extern "C" void func_001F8130(void* a, int b);
extern "C" UnkVirt_00395A10* func_00109970(void* a, int b);
extern "C" UnkVirt_00395A10* func_00109540(void* a, int b);
extern "C" void* func_001FE690(void* t);
extern "C" void* Bitset128_ConstructWithBit(void* t, int i);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" void GimSonicBobsleigh_SendSpringImpulse(void* a);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890E60);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" int func_00395A10(char* self, char* p) {
    if (*(u8*)(self + 0x1F8) == 1) {
        func_002AF780(getS(), 0x10D, self + 0xC0, 0, 1);
        *(u16*)(self + 4) = *(u16*)(self + 4) | 1;
        if (*(s32*)(p + 0x10) != 3) {
            func_001F8130(*(void**)(self + 0x1B4), 0);
        }
        UnkVirt_00395A10* a = func_00109970(self, 0);
        char t0[16], t1[16];
        void* r0 = func_001FE690(t0 + 0);
        a->v3(func_001FEE70(r0, Bitset128_ConstructWithBit(t1, 0xB)));
        UnkVirt_00395A10* b = func_00109540(self, 0);
        char t2[16], t3[16];
        void* r1 = func_001FE690(t2);
        b->v3(func_001FEE70(r1, Bitset128_ConstructWithBit(t3, 0x13)));
        GimSonicBobsleigh_SendSpringImpulse(self);
    }
    return 1;
}
