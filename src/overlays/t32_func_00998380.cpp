#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" void func_001F94D0(CVector_PHOENIX*, f32);
struct O;
typedef void (O::*PM)();
struct O {
    u8 p0[0x9B8]; f32 u9B8; u8 p1[0xA04 - 0x9BC]; s32 uA04; s32 uA08; u8 p2[0xA54 - 0xA0C]; f32 uA54; f32 uA58; u8 p3[4]; f32 uA60;
    u8 p4[0xA88 - 0xA64]; s32 uA88; u8 p5[0xB10 - 0xA8C]; CVector_PHOENIX uB10; u8 p6[0xBB0 - 0xB20]; s32 uBB0;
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
extern "C" void func_00988330(O*);
extern "C" void func_00987FA0(O*);
extern "C" void func_00988B50(O*);
extern "C" void func_00988C20(O*);
extern "C" void func_00987130(O*, CVector_PHOENIX*, f32, f32, f32);
extern "C" u32 func_00988E10(O*);
extern "C" s32 func_0098B060(O*);
extern "C" void func_009912C0(O*);
extern "C" void func_00998380(O* s) {
    func_0098AFC0(s);
    if (s->uA08 == 3) {
        if (s->uA58 == s->uA54) func_00988330(s);
        func_00987FA0(s);
        if (s->uBB0 == 0) func_00988B50(s);
        else func_00988C20(s);
    } else if (s->uA08 == 2) {
        if (s->uA60 >= 0.5f) {
            s->uA60 = s->uA60 - 0.2f;
            func_00984190(s->uB10, func_001F93C0(s->uB10));
            func_001F94D0(&s->uB10, s->uA60);
        } else {
            func_00984190(s->uB10, D_007C2DD0);
        }
    }
    func_00987130(s, &D_007C2DD0, 0.1f, 4.0f, 10.0f);
    if (s->u9B8 > (f32)func_00988E10(s)) {
        if (func_0098B060(s)) {
            if (s->uA88 == 0) func_009912C0(s);
            s->SetState(9);
        }
    }
}
