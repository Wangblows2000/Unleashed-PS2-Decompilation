/* t26: ENM_NIGH 0x008D22E0, 416 bytes. Build the collision filter for the given mode (0..2) from attribute terms and hand it to the collider at +0xA6C; roles TENTATIVE. */
#include "common.h"
struct Q { u8 b[16]; };
class UnkVirt_008D22E0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* f); };
extern "C" void* D_00872FAC;
extern "C" void* func_001FE7A0(Q* q, s32 a, s32 b);
extern "C" void* func_001FECE0(Q* q, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void* func_001FEB90(Q* q, s32 a, s32 b, s32 c, s32 d);
extern "C" void* func_001FE690(Q* q);
extern "C" void* Bitset128_ConstructWithBit(Q* q, s32 a);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" void func_008D22E0(u8* self, s32 mode) {
    if (*(void**)(self + 0xA6C) == 0) return;
    void* r;
    if (mode == 0) {
        Q q0; void* x = func_001FE7A0(&q0, 0x23, 0x25);
        Q q1; r = func_001FEF90(D_00872FAC, x, func_001FECE0(&q1, 0x26, 0x23, 0x25, 0x1B, 7));
        Q q2; x = func_001FE690(&q2);
        Q q3; r = func_001FEF90(r, x, Bitset128_ConstructWithBit(&q3, 8));
    } else if (mode == 1) {
        Q q0; void* x = func_001FE7A0(&q0, 0x23, 0x25);
        Q q1; r = func_001FEF90(D_00872FAC, x, func_001FEB90(&q1, 0x26, 0x23, 0x25, 0x1B));
        Q q2; x = func_001FE690(&q2);
        Q q3; r = func_001FEF90(r, x, Bitset128_ConstructWithBit(&q3, 8));
    } else if (mode == 2) {
        Q q0; void* x = func_001FE690(&q0);
        Q q1; r = func_001FEF90(D_00872FAC, x, Bitset128_ConstructWithBit(&q1, 0x26));
        Q q2; x = func_001FE690(&q2);
        Q q3; r = func_001FEF90(r, x, Bitset128_ConstructWithBit(&q3, 8));
    }
    (*(UnkVirt_008D22E0**)(self + 0xA6C))->v3(r);
}
