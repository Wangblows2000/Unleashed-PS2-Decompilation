#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY();
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* p);
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct Hit {
    u8 hit;
    u8 pad1[0xF];
    CVector_ENM_DAY n;
    CVector_ENM_DAY p;
    u8 pad30[0x10];
    Hit() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct O937380 {
    u8 pad0[0x520];
    u8 unk520[0x10];
    u8 unk530[0x628 - 0x530];
    void* unk628;
    u8 pad62C[0x668 - 0x62C];
    s32 unk668;
    u8 pad66C[4];
    CVector_ENM_DAY unk670;
    CVector_ENM_DAY unk680;
    u8 pad690[0x6A0 - 0x690];
    CVector_ENM_DAY unk6A0;
    u8 pad6B0[0x6C0 - 0x6B0];
    CVector_ENM_DAY unk6C0;
};
extern "C" void func_00212DD0(void* a, void* b);
extern "C" void func_002119A0(void* a, CVector_ENM_DAY* b);
extern "C" void func_00211690(void* a, void* b);
extern "C" void func_0020F470(void* a, f32 f);
extern "C" CVector_ENM_DAY func_00212E20(void* a);
extern "C" void func_00211A00(void* a, Hit* h, CVector_ENM_DAY* b, s32 n, f32 f);
extern "C" f32 func_001F9300(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" f32 func_0067B488(f32 x);
extern "C" void func_009382F0(O937380* self);
extern "C" CVector_ENM_DAY func_00212E90(void* a);
extern "C" void func_009383C0(O937380* self, const CVector_ENM_DAY& a, CVector_ENM_DAY b);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* a);
extern "C" void func_001F94D0(CVector_ENM_DAY* a, f32 f);
extern "C" CVector_ENM_DAY func_008D0870(const void* a, const CVector_ENM_DAY& b);
extern "C" void func_00278B40(O937380* self, const CVector_ENM_DAY& v);
extern "C" void func_00937380(O937380* self) {
    if (self->unk628) {
        func_00212DD0(self->unk628, self->unk520);
        func_002119A0(self->unk628, &self->unk6A0);
        func_00211690(self->unk628, self->unk530);
        func_0020F470(self->unk628, 1.0f);
        CVector_ENM_DAY t = func_00212E20(self->unk628);
        Hit h;
        func_00211A00(self->unk628, &h, &self->unk6A0, 1, 1.0f);
        if (h.hit) {
            s32 a = (s32)(10430.381f * func_0067B488(func_001F9300(&h.n, &CVector_ENM_DAY(0.0f, 1.0f, 0.0f))));
            if ((f32)a >= 8192.0f) {
                func_009382F0(self);
            } else {
                func_009383C0(self, func_00212E90(self->unk628), h.n);
            }
            return;
        }
    }
    if (!self->unk668) {
        CVector_ENM_DAY v;
        func_008CF260(v, self->unk6C0);
        CVector_ENM_DAY w = func_008D0AE0(self->unk680, self->unk670);
        func_008CF260(v, func_001F93C0(&v));
        func_001F94D0(&v, func_001F9300(&v, &w));
        func_00278B40(self, func_008D0870(&func_008D0870(self->unk520, self->unk6A0), v));
    } else {
        func_00278B40(self, func_008D0870(self->unk520, self->unk6A0));
    }
}
