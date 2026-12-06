#include "common.h"
struct Q464 { f32 x, y, z, w; };
class V464 { public: virtual void v0(f32); virtual void v1(f32); };
class O464 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct S464 {
    char pad0[0xC0];
    char mC0[0x188 - 0xC0];
    char q188[0x1AC - 0x188];
    void* p1AC;
    char pad1B0[0x1E8 - 0x1B0];
    char a1E8[0x210 - 0x1E8];
    V464 m210;
    char pad214[0x22C - 0x214];
    u32 n22C;
    char pad230[0x250 - 0x230];
    char v250[0x260 - 0x250];
    u8 b260;
};
extern "C" s32 func_001F8160(void* p);
extern "C" f32 func_001F7E30();
extern "C" void func_003D80C0(void* p, f32 v);
extern "C" void func_001F9F90(void* m, f32 a);
extern "C" void func_001FA0A0(void* m);
extern "C" Q464 func_00516E40(void* p);
extern "C" void func_001F9E80(void* m, const Q464& q);
extern "C" void func_001F9D70(void* m, void* v);
extern "C" O464* func_001090D0(S464* s, s32 a);
extern "C" O464* func_00109540(S464* s, s32 a);
extern "C" void func_002152F0(O464* o, void* m);
extern "C" void func_001FE260(O464* o, void* m);
extern "C" void func_00464920(S464* s, s32 a);
extern "C" void func_00464740(S464* s, s32 a);
extern "C" void func_00464860(S464* s);
extern "C" void func_004644B0(S464* s);
extern "C" void func_00464360(S464* self, f32 dt) {
    if (!func_001F8160(self->p1AC)) {
        func_00464920(self, 0);
        func_00464740(self, 0);
        return;
    }
    func_003D80C0(self->a1E8, func_001F7E30());
    self->m210.v1(dt);
    if (self->b260 != ((self->n22C & 8) != 0)) {
        self->b260 = (self->n22C & 8) != 0;
        if (self->b260) {
            func_001F9F90(self->mC0, 3.1415927f);
        } else {
            func_001FA0A0(self->mC0);
            func_001F9E80(self->mC0, func_00516E40(self->q188));
        }
    }
    func_001F9D70(self->mC0, self->v250);
    func_002152F0(func_001090D0(self, 0), self->mC0);
    func_001FE260(func_00109540(self, 0), self->mC0);
    func_00464920(self, 1);
    func_00464740(self, 1);
    func_00464860(self);
    func_004644B0(self);
}
