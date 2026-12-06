#include "common.h"
struct B16 { u8 b[16]; B16() {} };
class UnkVirt_00921CA0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* k); };
struct S { u8 pad[0xA3C]; UnkVirt_00921CA0* fA3C; };
extern "C" {
extern void* D_00872FAC;
void* func_001FEF90(void* a, void* b, void* c);
void* func_001FEE70(void* a, void* b);
void* func_001FE7A0(B16*, s32, s32);
void* func_001FEB90(B16*, s32, s32, s32, s32);
void* func_001FECE0(B16*, s32, s32, s32, s32, s32);
void* func_001FE690(B16*);
void* func_001FE6E0(B16*);
void* func_001FE860(B16*, s32, s32, s32);
void* Bitset128_ConstructWithBit(B16*, s32);
void* func_001FE730(B16*, s32);
void* func_001FE9D0(B16*, s32, s32);
}
extern "C" void func_00921CA0(S* self, s32 mode) {
    void* k;
    if (mode == 0) {
        void* a = func_001FE7A0(&B16(), 0x23, 0x25);
        k = func_001FEF90(D_00872FAC, a, func_001FEB90(&B16(), 0x26, 0x23, 0x25, 0x1B));
    } else if (mode == 1) {
        void* a = func_001FE7A0(&B16(), 0, 0x23);
        k = func_001FEE70(a, func_001FECE0(&B16(), 0x26, 0x23, 0x25, 0x1B, 0xB));
    } else if (mode == 6) {
        void* a = func_001FE690(&B16());
        k = func_001FEF90(D_00872FAC, a, func_001FE6E0(&B16()));
    } else if (mode == 2) {
        void* a = func_001FE860(&B16(), 3, 0x25, 0x23);
        k = func_001FEF90(D_00872FAC, a, func_001FEB90(&B16(), 0x26, 0x23, 0x25, 0x1B));
    } else if (mode == 3) {
        void* a = func_001FE690(&B16());
        k = func_001FEF90(D_00872FAC, a, Bitset128_ConstructWithBit(&B16(), 0x1B));
    } else if (mode == 5) {
        void* a = func_001FE730(&B16(), 0);
        k = func_001FEE70(a, func_001FE9D0(&B16(), 0x1B, 0xB));
    } else if (mode == 4) {
        void* a = func_001FE7A0(&B16(), 0x23, 0x25);
        k = func_001FEF90(D_00872FAC, a, func_001FEB90(&B16(), 0x26, 0x23, 0x25, 0x1B));
    }
    void* b = func_001FE690(&B16());
    k = func_001FEF90(k, b, Bitset128_ConstructWithBit(&B16(), 8));
    self->fA3C->v3(k);
}
