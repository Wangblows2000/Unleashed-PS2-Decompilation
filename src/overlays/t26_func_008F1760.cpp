/* t26: ENM_NIGH 0x008F1760, 424 bytes. Build the collision filter for the given mode (0..3) from attribute terms plus a common range term and hand it to the collider at +0xC40; roles TENTATIVE. */
#include "common.h"
struct Q { u8 b[16]; };
class UnkVirt_008F1760 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(void* f);
};
extern "C" void* D_00872FAC;
extern "C" void* func_001FE7A0(Q* q, s32 a, s32 b);
extern "C" void* func_001FEB90(Q* q, s32 a, s32 b, s32 c, s32 d);
extern "C" void* func_001FEA90(Q* q, s32 a, s32 b, s32 c);
extern "C" void* func_001FE690(Q* q);
extern "C" void* func_001FE9D0(Q* q, s32 a, s32 b);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" void func_008F1760(u8* self, s32 mode) {
    if (*(void**)(self + 0xC40) == 0) return;
    void* r;
    if (mode == 0) {
        Q q0; void* x = func_001FE7A0(&q0, 0x23, 0x25);
        Q q1; r = func_001FEF90(D_00872FAC, x, func_001FEB90(&q1, 0x26, 0x23, 0x25, 0x1B));
    } else if (mode == 1) {
        Q q0; void* x = func_001FE7A0(&q0, 0x23, 0x25);
        Q q1; r = func_001FEF90(D_00872FAC, x, func_001FEA90(&q1, 0x23, 0x25, 0x1B));
    } else if (mode == 2) {
        Q q0; void* x = func_001FE7A0(&q0, 0x23, 0x25);
        Q q1; r = func_001FEF90(D_00872FAC, x, func_001FEB90(&q1, 0x26, 0x23, 0x25, 0x1B));
    } else if (mode == 3) {
        Q q0; void* x = func_001FE7A0(&q0, 0x23, 0x25);
        Q q1; r = func_001FEF90(D_00872FAC, x, func_001FEB90(&q1, 0x26, 0x23, 0x25, 0x1B));
    }
    Q q2; void* x = func_001FE690(&q2);
    Q q3; r = func_001FEF90(r, x, func_001FE9D0(&q3, 8, 0x1E));
    (*(UnkVirt_008F1760**)(self + 0xC40))->v9(r);
}
