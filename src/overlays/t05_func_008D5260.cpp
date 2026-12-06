#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() {}
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
struct R8D5260 {
    u8 hit;
    u8 pad1[0xF];
    CVector_ENM_DAY n;
    CVector_ENM_DAY p;
    u8 pad30[0x10];
    R8D5260() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct O8D5260 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    u8 pad530[0xA34 - 0x530];
    void* unkA34;
    u8 padA38[0xA44 - 0xA38];
    s32 unkA44;
    u8 padA48[0xA70 - 0xA48];
    CVector_ENM_DAY unkA70;
    CVector_ENM_DAY unkA80;
};
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008CF2B0(CVector_ENM_DAY* a);
extern "C" CVector_ENM_DAY func_001F93C0(CVector_ENM_DAY* a);
extern "C" void func_00212DD0(void* o, CVector_ENM_DAY* p);
extern "C" void func_002119A0(void* o, CVector_ENM_DAY* p);
extern "C" void func_0020F470(void* o, f32 t);
extern "C" CVector_ENM_DAY func_00212E20(void* o);
extern "C" void func_00211A00(void* o, R8D5260* r, const CVector_ENM_DAY& d, s32 n, f32 t);
extern "C" void func_008D5260(O8D5260* self) {
    CVector_ENM_DAY a(&self->unkA70);
    func_008CF260(&self->unkA80, self->unk520);
    func_00212DD0(self->unkA34, &self->unk520);
    func_002119A0(self->unkA34, &a);
    func_0020F470(self->unkA34, 1.0f / 60.0f);
    CVector_ENM_DAY c = func_00212E20(self->unkA34);
    R8D5260 r;
    CVector_ENM_DAY d = func_008CF2B0(&a);
    func_008CF260(&d, func_001F93C0(&d));
    func_00211A00(self->unkA34, &r, func_008CF2B0(&d), 1, 1.0f / 60.0f);
    if (r.hit) {
        self->unkA44 = 1;
    } else {
        self->unkA44 = 0;
    }
    func_008CF260(&self->unk520, c);
}
