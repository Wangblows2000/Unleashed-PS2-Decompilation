#include "common.h"
// Constructor (TENTATIVE): bases CSonicMotionExtend_Construct and NNTexList_Construct (+0x1D0), vptrs D_0084B2D0/+0xE4
// D_0084B2E8/+0x160 D_0084B310/+0x1D0 D_0084B320, member func_0029BB30 (+0x1F0), and two callbacks
// (+0x228, +0x23C) bound to this via func_0015FB30/func_0015FBA0.
class O {
public:
    void func_0015E700();
    void func_0015E6F0();
};
typedef void (O::*PM)();
struct Bind { f32 a, b, c, d; };
extern "C" u8 D_0084B2D0[];
extern "C" u8 D_0084B2E8[];
extern "C" u8 D_0084B310[];
extern "C" u8 D_0084B320[];
extern "C" void CSonicMotionExtend_Construct(void* p);
extern "C" void NNTexList_Construct(void* p);
extern "C" void func_0029BB30(void* p);
extern "C" Bind func_0015FB30(PM pm, void* o);
extern "C" Bind func_0015FBA0(PM pm, void* o);
extern "C" void func_0015E6A0(void* f);
extern "C" void func_0015E5B0(void* f, const Bind& b);
extern "C" void func_0015E560(void* f);
extern "C" void func_0015E440(void* f, const Bind& b);
inline void set1(char* f, Bind b) { func_0015E6A0(f); func_0015E5B0(f, b); }
inline void set2(char* f, Bind b) { func_0015E560(f); func_0015E440(f, b); }
extern "C" char* CSonicAnimation_Construct(char* self) {
    CSonicMotionExtend_Construct(self);
    NNTexList_Construct(self + 0x1D0);
    *(u8**)(self + 0) = D_0084B2D0;
    *(u8**)(self + 0xE4) = D_0084B2E8;
    *(u8**)(self + 0x160) = D_0084B310;
    *(u8**)(self + 0x1D0) = D_0084B320;
    *(s32*)(self + 0x1E8) = 0;
    *(s32*)(self + 0x1EC) = 0;
    func_0029BB30(self + 0x1F0);
    *(s32*)(self + 0x224) = 0;
    *(s32*)(self + 0x228) = 0;
    *(s32*)(self + 0x23C) = 0;
    self[0x25C] = 0;
    *(f32*)(self + 0x260) = 0.25f;
    set1(self + 0x228, func_0015FB30(&O::func_0015E700, self));
    set2(self + 0x23C, func_0015FBA0(&O::func_0015E6F0, self));
    *(s32*)(self + 0x250) = -1;
    *(s32*)(self + 0x254) = 0;
    *(s32*)(self + 0x258) = 0;
    return self;
}
/* CSonicAnimation_Construct was func_0015E310 (address 0x0015E310); evidence: analysis/naming/names.csv */
