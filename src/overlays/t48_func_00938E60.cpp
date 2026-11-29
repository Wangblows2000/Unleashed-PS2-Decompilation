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
struct O938E60 {
    u8 pad0[0x520];
    u8 unk520[0x10];
    u8 unk530[0x5E8 - 0x530];
    void* unk5E8;
    u8 pad5EC[0x628 - 0x5EC];
    s32 unk628;
    u8 pad62C[4];
    C_008621F8 unk630;
    C_008621F8 unk640;
    u8 pad650[0x660 - 0x650];
    C_008621F8 unk660;
    u8 pad670[0x680 - 0x670];
    C_008621F8 unk680;
};
extern "C" void func_00212DD0(void* a, void* b);
extern "C" void func_002119A0(void* a, C_008621F8* b);
extern "C" void func_00211690(void* a, void* b);
extern "C" void func_0020F470(void* a, f32 f);
extern "C" C_008621F8 func_00212E20(void* a);
extern "C" void func_00211A00(void* a, Hit* h, C_008621F8* b, s32 n, f32 f);
extern "C" f32 func_001F9300(const C_008621F8* a, const C_008621F8* b);
extern "C" f32 func_0067B488(f32 x);
extern "C" void func_0093A0D0(O938E60* self);
extern "C" C_008621F8 func_00212E90(void* a);
extern "C" void func_0093A1A0(O938E60* self, const C_008621F8& a, C_008621F8 b);
extern "C" C_008621F8 func_008CF260(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_001F93C0(const C_008621F8* a);
extern "C" void func_001F94D0(C_008621F8* a, f32 f);
extern "C" C_008621F8 func_008D0870(const void* a, const C_008621F8& b);
extern "C" void func_00278B40(O938E60* self, const C_008621F8& v);
extern "C" void func_00938E60(O938E60* self) {
    if (self->unk5E8) {
        func_00212DD0(self->unk5E8, self->unk520);
        func_002119A0(self->unk5E8, &self->unk660);
        func_00211690(self->unk5E8, self->unk530);
        func_0020F470(self->unk5E8, 1.0f);
        C_008621F8 t = func_00212E20(self->unk5E8);
        Hit h;
        func_00211A00(self->unk5E8, &h, &self->unk660, 1, 1.0f);
        if (h.hit) {
            s32 a = (s32)(10430.381f * func_0067B488(func_001F9300(&h.n, &C_008621F8(0.0f, 1.0f, 0.0f))));
            if ((f32)a >= 8192.0f) {
                func_0093A0D0(self);
            } else {
                func_0093A1A0(self, func_00212E90(self->unk5E8), h.n);
            }
            return;
        }
    }
    if (!self->unk628) {
        C_008621F8 v;
        func_008CF260(v, self->unk680);
        C_008621F8 w = func_008D0AE0(self->unk640, self->unk630);
        func_008CF260(v, func_001F93C0(&v));
        func_001F94D0(&v, func_001F9300(&v, &w));
        func_00278B40(self, func_008D0870(&func_008D0870(self->unk520, self->unk660), v));
    } else {
        func_00278B40(self, func_008D0870(self->unk520, self->unk660));
    }
}
