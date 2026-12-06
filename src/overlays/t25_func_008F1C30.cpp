#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY() {}
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Hit {
    u8 hit;
    u8 pad1[0xF];
    CVector_ENM_DAY normal;
    CVector_ENM_DAY pos;
    u8 pad30[0x10];
    Hit() : hit(0), normal(0.0f, 1.0f, 0.0f), pos(0.0f, 0.0f, 0.0f) {}
};
struct O8F1C30 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    u8 pad530[0xA80 - 0x530];
    void* unkA70;
    u8 padA84[0xA94 - 0xA84];
    s32 unkA94;
    s32 unkA80;
    u8 padA9C[0xAA8 - 0xA9C];
    s32 unkA90;
    u8 padAAC[0xB00 - 0xAAC];
    CVector_ENM_DAY unkAA0;
};
extern "C" f32 D_007A7094[];
extern "C" f32 D_008709B4;
extern "C" void func_00212DD0(void* o, CVector_ENM_DAY* p);
extern "C" void func_002119A0(void* o, CVector_ENM_DAY* p);
extern "C" void func_0020F470(void* o, f32 f);
extern "C" CVector_ENM_DAY func_00212E20(void* o);
extern "C" CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY& a);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& a);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" void func_00211A00(void* o, Hit* h, const CVector_ENM_DAY& v, s32 n, f32 f);
extern "C" f32 func_001F96E0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" void func_001F9A70(CVector_ENM_DAY* d, const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" void func_001F94D0(CVector_ENM_DAY* d, f32 f);
extern "C" void func_001F92E0(CVector_ENM_DAY* d, const CVector_ENM_DAY& a);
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
    CVector_ENM_DAY r = func_00212E20(self->unkA70);
    Hit h;
    CVector_ENM_DAY t = func_008CF2B0(self->unkAA0);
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
