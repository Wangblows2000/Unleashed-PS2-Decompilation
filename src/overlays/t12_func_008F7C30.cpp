/* t12: ENM_NIGH 0x008F7C30, 320 bytes. State enter: flag the owner, compare the flattened direction to the target against the facing and choose turn mode 0xF or 0x10; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548(const C_00866548& o) { func_001F9760(this, &o); }
    virtual ~C_00866548() {}
};
extern "C" f32 D_00870468;
extern "C" u8* func_00164070(void* s);
extern "C" C_00866548 func_008F0CC0(u8* o);
extern "C" C_00866548 func_008D2A00(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_001F93C0(const C_00866548& a);
extern "C" C_00866548 func_008DB220(const C_00866548& a, const C_00866548& b);
extern "C" void func_008F1B80(u8* o, s32 id);
extern "C" void func_008F1960(u8* o, s32 mode, s32 b, s32 c, f32 f);
extern "C" void EnmKillerBee_CStateAvoid_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(o + 0xA14) = 1;
    *(s32*)(o + 0xA50) = 1;
    C_00866548 fwd(*(C_00866548*)(o + 0xA70));
    C_00866548 tgt = func_008F0CC0(o);
    C_00866548 pos(*(C_00866548*)(o + 0x520));
    pos.y = 0.0f;
    tgt.y = 0.0f;
    C_00866548 d = func_008D2A00(tgt, pos);
    func_001F93C0(d);
    d.y = 0.0f;
    fwd.y = 0.0f;
    C_00866548 c = func_008DB220(fwd, d);
    func_008F1B80(o, 0x335AE);
    if (c.y < 0.0f) {
        func_008F1960(o, 0xF, 1, 0, D_00870468);
        *(s32*)(self + 0x5C) = 0;
    } else {
        func_008F1960(o, 0x10, 1, 0, D_00870468);
        *(s32*)(self + 0x5C) = 1;
    }
}
