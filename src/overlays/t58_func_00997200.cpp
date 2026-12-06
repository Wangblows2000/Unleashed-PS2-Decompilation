#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_PHOENIX() { func_001F94C0(this); }
    virtual ~CVector_PHOENIX() {}
};
struct Q { u8 b[0x40]; };
struct E { CVector_PHOENIX v; u8 pad[0x10]; };
struct O {
    u8 p0[0x520]; CVector_PHOENIX u520;
    u8 p2[0x9B8 - 0x530]; s32 u9B8; u8 p3[0xA04 - 0x9BC]; s32 uA04; s32 uA08;
    u8 p4[0xA54 - 0xA0C]; f32 fA54; f32 fA58; f32 fA5C; f32 fA60; u8 p5[0xA70 - 0xA64]; s32 uA70;
    u8 p6[0xA7C - 0xA74]; s32 uA7C; u8 p7[0xB10 - 0xA80]; CVector_PHOENIX vB10;
    u8 p8[0xD40 - 0xB20]; E aD40[1];
    void func_009966E0(); void func_00996A20(); void func_00996B00(); void func_00997B10(); void func_00996D10(); void func_00997080(); void func_00997C20(); void func_00997FB0(); void func_00998310(); void func_00998800(); void func_00998330(); void func_00998DB0(); void func_00999A40(); void func_00999DB0(); void func_0099A0C0(); void func_0099A880(); void func_0099AA20(); void func_0099AAB0();
    void SetState(s32 n);
};
typedef void (O::*PM)();
inline void O::SetState(s32 n) {
    PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
    uA08 = uA04;
    uA04 = n;
    u9B8 = 0;
    (this->*tab[uA04])();
}

extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" void* func_00987860(O*);
extern "C" s32 func_00322280(void*);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" s32 func_009883E0(O*, CVector_PHOENIX*);
extern "C" void func_003225D0(void*, f32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" f32 func_001F94F0(const CVector_PHOENIX*, const CVector_PHOENIX*);
extern "C" void func_0098B600(O*);
extern "C" void func_00987B50(O*);
extern "C" void func_00988C20(O*);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX&);
extern "C" void func_001F94D0(CVector_PHOENIX*, f32);
extern "C" void func_001F92E0(CVector_PHOENIX*, const CVector_PHOENIX&);
extern "C" void func_00987C10(O*);
extern "C" void func_0098AF70(O*);
extern "C" void func_00988B50(O*);
extern "C" CVector_PHOENIX func_001F9C80(const Q&);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_00278F40(O*, f32);
extern "C" f32 func_00278FB0(O*, f32);
static inline f32 Ang(f32 r) { return (f32)(s32)(10430.378f * r) * 0.0054931640625f; }
extern "C" void func_00997200(O* s) {
    s32 flag = 0;
    CVector_PHOENIX v0;
    CVector_PHOENIX v1;
    Q m;
    void* o = func_00987860(s);
    if (func_00322280(o)) {
        CVector_PHOENIX v2;
        func_00984190(v2, s->aD40[s->uA70].v);
        if (func_009883E0(s, &s->u520)) flag = 1;
        func_003225D0(o, s->fA54, &m);
        func_00984190(v1, func_001F9D00(m));
        f32 d = func_001F94F0(&v1, &s->u520);
        func_0098B600(s);
        if (d < 15.0f && s->uA7C == 1) {
            func_00987B50(s);
            func_00988C20(s);
            func_00984190(v0, func_00984D10(v1, s->u520));
            func_00984190(s->vB10, func_001F93C0(v0));
            func_001F94D0(&s->vB10, s->fA60);
            if (d < 0.5f) {
                func_00984190(v0, func_00984D10(v1, s->u520));
                func_001F92E0(&s->u520, v0);
                func_00984190(s->vB10, D_007C2DD0);
                func_00987C10(s);
                func_0098AF70(s);
                flag = 1;
            } else {
                flag = 0;
            }
        } else {
            func_00988B50(s);
        }
        if (flag) {
            CVector_PHOENIX a = func_001F9C80(m);
            CVector_PHOENIX b = func_001F93C0(s->vB10);
            f32 r = func_00278F40(s, Ang(func_0067B4B8(a.z, a.x)));
            if (fabsf(func_00278FB0(s, r - func_00278F40(s, Ang(func_0067B4B8(b.z, b.x))))) < 90.0f) s->fA58 = s->fA5C;
            else s->fA58 = 0.0f;
            if (s->uA7C == 0) s->SetState(2);
            else if (s->uA7C == 1) s->SetState(3);
        }
    }
}
