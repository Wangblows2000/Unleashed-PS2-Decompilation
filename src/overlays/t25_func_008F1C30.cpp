#include "common.h"
struct C_008621F8 {
    f32 x, y, z;
    C_008621F8() {}
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_008621F8() {}
};
struct Hit {
    u8 hit;
    u8 pad1[0xF];
    C_008621F8 normal;
    C_008621F8 pos;
    u8 pad30[0x10];
    Hit() : hit(0), normal(0.0f, 1.0f, 0.0f), pos(0.0f, 0.0f, 0.0f) {}
};
struct O8F1C30 {
    u8 pad0[0x520];
    C_008621F8 unk520;
    u8 pad530[0xA80 - 0x530];
    void* unkA70;
    u8 padA84[0xA94 - 0xA84];
    s32 unkA94;
    s32 unkA80;
    u8 padA9C[0xAA8 - 0xA9C];
    s32 unkA90;
    u8 padAAC[0xB00 - 0xAAC];
    C_008621F8 unkAA0;
};
extern "C" f32 D_007A7094[];
extern "C" f32 D_008709B4;
extern "C" void func_00212DD0(void* o, C_008621F8* p);
extern "C" void func_002119A0(void* o, C_008621F8* p);
extern "C" void func_0020F470(void* o, f32 f);
extern "C" C_008621F8 func_00212E20(void* o);
extern "C" C_008621F8 func_008CF2B0(const C_008621F8& a);
extern "C" C_008621F8 func_001F93C0(const C_008621F8& a);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 s);
extern "C" void func_00211A00(void* o, Hit* h, const C_008621F8& v, s32 n, f32 f);
extern "C" f32 func_001F96E0(const C_008621F8* a, const C_008621F8* b);
extern "C" void func_001F9A70(C_008621F8* d, const C_008621F8* a, const C_008621F8* b);
extern "C" void func_001F94D0(C_008621F8* d, f32 f);
extern "C" void func_001F92E0(C_008621F8* d, const C_008621F8& a);
extern "C" void func_008F1C30(O8F1C30* self) {
    if (self->unkA70 == 0) return;
    if (self->unkA90 == 0) return;
    if (self->unkA94 == 0) {
        if (self->unkA80) {
            *(f32*)((u8*)self + 0xB04) = D_007A7094[0] * D_008709B4;
        } else {
            *(f32*)((u8*)self + 0xB04) = *(f32*)((u8*)self + 0xB04) + D_007A7094[0] * D_008709B4;
        }
    } else {
        *(f32*)((u8*)self + 0xB04) = 0.0f;
    }
    func_00212DD0(self->unkA70, &self->unk520);
    func_002119A0(self->unkA70, &self->unkAA0);
    func_0020F470(self->unkA70, D_008709B4);
    C_008621F8 r = func_00212E20(self->unkA70);
    Hit h;
    C_008621F8 t = func_008CF2B0(self->unkAA0);
    func_008CF260(&t, func_001F93C0(t));
    func_00211A00(self->unkA70, &h, func_008CF2B0(t), 1, D_008709B4);
    if (h.hit) {
        if (self->unkA80 == 0) {
            if (func_001F96E0(&h.normal, &self->unkAA0) < 0.0f) {
                func_001F9A70(&self->unkAA0, &self->unkAA0, &h.normal);
                func_001F94D0(&self->unkAA0, 0.0f);
                self->unkA80 = 1;
                func_001F92E0(&r, func_008CF250(self->unkAA0, D_008709B4));
            }
        }
    } else {
        self->unkA80 = 0;
    }
    func_008CF260(&self->unk520, r);
}
