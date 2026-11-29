#include "common.h"
struct T16 { u32 w[4]; };
struct CC_001FE730 : T16 { CC_001FE730(s32 n); };
struct CC_001FE690 : T16 { CC_001FE690(); };
struct CC_001FEB90 : T16 { CC_001FEB90(s32 a, s32 b, s32 c, s32 d); };
struct CC_001FEA90 : T16 { CC_001FEA90(s32 a, s32 b, s32 c); };
struct CC_001FE960 : T16 { CC_001FE960(s32 a); };
struct CC_001FE9D0 : T16 { CC_001FE9D0(s32 a, s32 b); };
class UnkVirt_009695F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(void* p);
};
struct S { char pad[0xC50]; UnkVirt_009695F0* pC50; };
extern "C" void* D_00872FAC;
extern "C" void* func_001FEF90(void* base, const T16& a, const T16& b);
extern "C" void func_009695F0(S* s, s32 mode) {
    if (s->pC50) {
        void* r;
        if (mode == 0 || mode == 3) {
            r = func_001FEF90(D_00872FAC, CC_001FE730(0x25), CC_001FEB90(0x26, 0x23, 0x25, 0x1B));
        } else if (mode == 1) {
            r = func_001FEF90(D_00872FAC, CC_001FE690(), CC_001FEA90(0x23, 0x25, 0x1B));
        } else if (mode == 2) {
            r = func_001FEF90(D_00872FAC, CC_001FE730(0x25), CC_001FEA90(0x23, 0x25, 0x1B));
        }
        if (mode != 3) {
            r = func_001FEF90(r, CC_001FE690(), CC_001FE9D0(8, 0x1E));
        } else {
            r = func_001FEF90(r, CC_001FE690(), CC_001FE960(8));
        }
        s->pC50->v3(r);
    }
}
