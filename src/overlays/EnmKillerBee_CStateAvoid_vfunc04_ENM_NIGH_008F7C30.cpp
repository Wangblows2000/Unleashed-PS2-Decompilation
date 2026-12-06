/* t12: ENM_NIGH 0x008F7C30, 320 bytes. State enter: flag the owner, compare the flattened direction to the target against the facing and choose turn mode 0xF or 0x10; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" u8* func_00164070(void* s);
extern "C" CVector_ENM_NIGH func_008F0CC0(u8* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& a);
extern "C" CVector_ENM_NIGH func_008DB220(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_008F1B80(u8* o, s32 id);
extern "C" void func_008F1960(u8* o, s32 mode, s32 b, s32 c, f32 f);
extern "C" void EnmKillerBee_CStateAvoid_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(o + 0xA14) = 1;
    *(s32*)(o + 0xA50) = 1;
    CVector_ENM_NIGH fwd(*(CVector_ENM_NIGH*)(o + 0xA70));
    CVector_ENM_NIGH tgt = func_008F0CC0(o);
    CVector_ENM_NIGH pos(*(CVector_ENM_NIGH*)(o + 0x520));
    pos.y = 0.0f;
    tgt.y = 0.0f;
    CVector_ENM_NIGH d = func_008D2A00(tgt, pos);
    func_001F93C0(d);
    d.y = 0.0f;
    fwd.y = 0.0f;
    CVector_ENM_NIGH c = func_008DB220(fwd, d);
    func_008F1B80(o, 0x335AE);
    if (c.y < 0.0f) {
        func_008F1960(o, 0xF, 1, 0, D_00870468);
        *(s32*)(self + 0x5C) = 0;
    } else {
        func_008F1960(o, 0x10, 1, 0, D_00870468);
        *(s32*)(self + 0x5C) = 1;
    }
}
