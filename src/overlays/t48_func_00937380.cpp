#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8();
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F94C0(C_008621F8* p);
extern "C" void func_001F9760(C_008621F8* d, const C_008621F8* s);
inline C_008621F8::C_008621F8() { func_001F94C0(this); }
inline C_008621F8::C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
struct Hit {
    u8 hit;
    u8 pad1[0xF];
    C_008621F8 n;
    C_008621F8 p;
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
    C_008621F8 unk670;
    C_008621F8 unk680;
    u8 pad690[0x6A0 - 0x690];
    C_008621F8 unk6A0;
    u8 pad6B0[0x6C0 - 0x6B0];
    C_008621F8 unk6C0;
};
extern "C" void func_00212DD0(void* a, void* b);
extern "C" void func_002119A0(void* a, C_008621F8* b);
extern "C" void func_00211690(void* a, void* b);
extern "C" void func_0020F470(void* a, f32 f);
extern "C" C_008621F8 func_00212E20(void* a);
extern "C" void func_00211A00(void* a, Hit* h, C_008621F8* b, s32 n, f32 f);
extern "C" f32 func_001F9300(const C_008621F8* a, const C_008621F8* b);
extern "C" f32 func_0067B488(f32 x);
extern "C" void func_009382F0(O937380* self);
extern "C" C_008621F8 func_00212E90(void* a);
extern "C" void func_009383C0(O937380* self, const C_008621F8& a, C_008621F8 b);
extern "C" C_008621F8 func_008CF260(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_001F93C0(const C_008621F8* a);
extern "C" void func_001F94D0(C_008621F8* a, f32 f);
extern "C" C_008621F8 func_008D0870(const void* a, const C_008621F8& b);
extern "C" void func_00278B40(O937380* self, const C_008621F8& v);
extern "C" void func_00937380(O937380* self) {
    if (self->unk628) {
        func_00212DD0(self->unk628, self->unk520);
        func_002119A0(self->unk628, &self->unk6A0);
        func_00211690(self->unk628, self->unk530);
        func_0020F470(self->unk628, 1.0f);
        C_008621F8 t = func_00212E20(self->unk628);
        Hit h;
        func_00211A00(self->unk628, &h, &self->unk6A0, 1, 1.0f);
        if (h.hit) {
            s32 a = (s32)(10430.381f * func_0067B488(func_001F9300(&h.n, &C_008621F8(0.0f, 1.0f, 0.0f))));
            if ((f32)a >= 8192.0f) {
                func_009382F0(self);
            } else {
                func_009383C0(self, func_00212E90(self->unk628), h.n);
            }
            return;
        }
    }
    if (!self->unk668) {
        C_008621F8 v;
        func_008CF260(v, self->unk6C0);
        C_008621F8 w = func_008D0AE0(self->unk680, self->unk670);
        func_008CF260(v, func_001F93C0(&v));
        func_001F94D0(&v, func_001F9300(&v, &w));
        func_00278B40(self, func_008D0870(&func_008D0870(self->unk520, self->unk6A0), v));
    } else {
        func_00278B40(self, func_008D0870(self->unk520, self->unk6A0));
    }
}
