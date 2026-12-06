#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
struct Q { u8 b[0x40]; };
extern "C" Q D_007C2DE0;
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" void func_001FA490(Q*, const Q*);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
struct O;
typedef void (O::*PM)();
struct O {
    u8 p0[0x9B8]; f32 u9B8; u8 p1[0xA04 - 0x9BC]; s32 uA04; s32 uA08; u8 p2[0xB10 - 0xA0C]; CVector_PHOENIX uB10;
    void func_009966E0(); void func_00996A20(); void func_00996B00(); void func_00997B10(); void func_00996D10(); void func_00997080(); void func_00997C20(); void func_00997FB0(); void func_00998310(); void func_00998800(); void func_00998330(); void func_00998DB0(); void func_00999A40(); void func_00999DB0(); void func_0099A0C0(); void func_0099A880(); void func_0099AA20(); void func_0099AAB0();
    void SetState(s32 n) {
        PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
        uA08 = uA04;
        uA04 = n;
        u9B8 = 0;
        (this->*tab[uA04])();
    }
};
extern "C" void func_0098AFC0(O*);
extern "C" void func_00987250(O*);
extern "C" void func_00996D20(O* s) {
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    func_0098AFC0(s);
    s->uB10.y = 2.0f;
    func_00987250(s);
    if (s->u9B8 > 50.0f) {
        func_00984190(s->uB10, D_007C2DD0);
        s->SetState(5);
    }
}
