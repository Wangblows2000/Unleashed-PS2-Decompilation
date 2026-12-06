#include "common.h"
struct B16 { u8 b[16]; B16() {} };
class UnkVirt_0095F0F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* k);
};
struct S {
    u8 pad0[0xCA0];
    UnkVirt_0095F0F0* pCA0;
};
extern "C" void* D_00872FAC;
extern "C" void* func_001FE7A0(B16*, s32, s32);
extern "C" void* func_001FE730(B16*, s32);
extern "C" void* func_001FECE0(B16*, s32, s32, s32, s32, s32);
extern "C" void* func_001FEA90(B16*, s32, s32, s32);
extern "C" void* func_001FE690(B16*);
extern "C" void* Bitset128_ConstructWithBit(B16*, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" void func_0095F0F0(S* t, s32 mode) {
    if (t->pCA0) {
        void* r;
        if (mode == 0) {
            r = func_001FE7A0(&B16(), 0x23, 0x25);
            void* b = func_001FECE0(&B16(), 0x26, 0x23, 0x25, 0x1B, 7);
            r = func_001FEF90(D_00872FAC, r, b);
            void* c = func_001FE690(&B16());
            void* d = Bitset128_ConstructWithBit(&B16(), 8);
            r = func_001FEF90(r, c, d);
        } else if (mode == 1) {
            r = func_001FE690(&B16());
            void* b = func_001FEA90(&B16(), 0x23, 0x25, 0x1B);
            void* k1 = func_001FEF90(D_00872FAC, r, b);
            r = func_001FE690(&B16());
            void* d = Bitset128_ConstructWithBit(&B16(), 8);
            r = func_001FEF90(k1, r, d);
        } else if (mode == 2) {
            r = func_001FE730(&B16(), 0x23);
            void* b = func_001FEA90(&B16(), 0x23, 0x25, 0x1B);
            void* k1 = func_001FEF90(D_00872FAC, r, b);
            r = func_001FE690(&B16());
            void* d = Bitset128_ConstructWithBit(&B16(), 8);
            r = func_001FEF90(k1, r, d);
        } else if (mode == 3) {
            r = func_001FE730(&B16(), 0x23);
            void* b = func_001FEA90(&B16(), 0x26, 0x1B, 7);
            r = func_001FEF90(D_00872FAC, r, b);
        }
        t->pCA0->v3(r);
    }
}
