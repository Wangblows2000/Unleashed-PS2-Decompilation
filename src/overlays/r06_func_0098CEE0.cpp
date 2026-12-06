#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct Q { f32 x, y, z, w; };
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" Q func_001F8AC0(const CVector_PHOENIX& v, s32 n);
struct O {
    u8 p0[0x9A0]; CVector_PHOENIX u9a0; f32 u9b0; s32 u9b4;
    u8 p1[0xB10 - 0x9B8]; CVector_PHOENIX ub10; u8 p2[0x10]; f32 ub30;
    u8 p2b[0xB50 - 0xB34]; CVector_PHOENIX ub50;
    u8 p3[0xBB4 - 0xB60]; s32 ubb4; s32 ubb8; s32 ubbc; s32 ubc0; s32 ubc4; s32 ubc8; s32 ubcc;
    u8 p4[0xCD0 - 0xBD0]; f32 ucd0; u8 p5[0xCE0 - 0xCD4]; Q uce0;
    void func_0098B150(); void func_0098B360();
    bool Busy() { return u9b4 != 0; }
};
typedef void (O::*PM)();
extern "C" void func_00988700(O* s);
extern "C" void func_0098E5D0(O* s, s32 a, s32 b, s32 c, f32 d);
extern "C" s32 func_00987000(O* s);
extern "C" void func_00995B40(O* s, s32 a, s32 b, s32 c);
extern "C" void func_0098CEE0(O* s) {
    PM tab[2] = { &O::func_0098B150, &O::func_0098B360 };
    (s->*tab[s->ubb4])();
    func_00984190(s->u9a0, s->ub50);
    s->u9b0 = 10.0f;
    s->u9b4 = 1;
    func_00988700(s);
    u8 d = s->Busy() ^ 1;
    if (d) {
        if (s->ubc4 == 0) {
            s->ubc8 = 1;
        } else {
            s->ubc8 = 0;
        }
        if (s->ubc4) {
            s->ub30 = 20.0f;
            func_00984190(s->ub10, D_007C2DD0);
            s->ucd0 = 0.0f;
            s->uce0 = func_001F8AC0(CVector_PHOENIX(0.0f, 0.0f, 1.0f), (s32)(182.04443359375f * s->ucd0));
            s->ubb4 = 0;
            s->ubb8 = 0;
            s->ubc0 = 0;
            s->ubc4 = 0;
            s->ubcc = 1;
            func_0098E5D0(s, 0xE, 0, 0, 0.2f);
            s->ubb4 = 0;
            if (func_00987000(s) >= 0) {
                func_00995B40(s, 1, 5, 0);
            } else {
                s->ubbc = 2;
            }
        }
    }
}
