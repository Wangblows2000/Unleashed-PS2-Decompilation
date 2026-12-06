#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
extern "C" s32 func_001FEE70(const CC_001FE690& a, const CC_001FE960& b);
extern "C" void func_008F1620(void* self, s32 f, s32 key, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, f32 r);
extern "C" s32 D_00940C48[];
extern "C" s32 D_00940C58[];
inline s32 MakeFilter(s32 n) { return func_001FEE70(CC_001FE690(), CC_001FE960(n)); }
extern "C" void func_008FB680(void* self) {
    s32 f = MakeFilter(0x10);
    func_008F1620(self, f, D_00940C48[0], CVector_ENM_DAY(-0.25f, -0.25f, 0.0f), CVector_ENM_DAY(0.25f, -0.25f, 0.0f), 0.27f);
    func_008F1620(self, f, D_00940C58[0], CVector_ENM_DAY(-0.2f, -0.2f, 0.0f), CVector_ENM_DAY(0.2f, -0.2f, 0.0f), 0.27f);
}
