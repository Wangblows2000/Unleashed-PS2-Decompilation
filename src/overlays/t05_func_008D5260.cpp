#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() {}
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8* in);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* out, const C_008621F8* in);
inline C_008621F8::C_008621F8(const C_008621F8* in) {
    func_001F9760(this, in);
}
struct R8D5260 {
    u8 hit;
    u8 pad1[0xF];
    C_008621F8 n;
    C_008621F8 p;
    u8 pad30[0x10];
    R8D5260() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct O8D5260 {
    u8 pad0[0x520];
    C_008621F8 unk520;
    u8 pad530[0xA34 - 0x530];
    void* unkA34;
    u8 padA38[0xA44 - 0xA38];
    s32 unkA44;
    u8 padA48[0xA70 - 0xA48];
    C_008621F8 unkA70;
    C_008621F8 unkA80;
};
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" C_008621F8 func_008CF2B0(C_008621F8* a);
extern "C" C_008621F8 func_001F93C0(C_008621F8* a);
extern "C" void func_00212DD0(void* o, C_008621F8* p);
extern "C" void func_002119A0(void* o, C_008621F8* p);
extern "C" void func_0020F470(void* o, f32 t);
extern "C" C_008621F8 func_00212E20(void* o);
extern "C" void func_00211A00(void* o, R8D5260* r, const C_008621F8& d, s32 n, f32 t);
extern "C" void func_008D5260(O8D5260* self) {
    C_008621F8 a(&self->unkA70);
    func_008CF260(&self->unkA80, self->unk520);
    func_00212DD0(self->unkA34, &self->unk520);
    func_002119A0(self->unkA34, &a);
    func_0020F470(self->unkA34, 1.0f / 60.0f);
    C_008621F8 c = func_00212E20(self->unkA34);
    R8D5260 r;
    C_008621F8 d = func_008CF2B0(&a);
    func_008CF260(&d, func_001F93C0(&d));
    func_00211A00(self->unkA34, &r, func_008CF2B0(&d), 1, 1.0f / 60.0f);
    if (r.hit) {
        self->unkA44 = 1;
    } else {
        self->unkA44 = 0;
    }
    func_008CF260(&self->unk520, c);
}
