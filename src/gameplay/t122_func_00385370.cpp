#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct O {
    char p0[0x520]; char m520[4];
    char p1[0xA14 - 0x524]; s32 mA14; s32 mA18; s32 mA1C; char p2[0xA2C - 0xA20]; s32 mA2C; char p3[4]; s32 mA34;
    char p4[0xA48 - 0xA38]; s32 mA48; char p9[4]; char mA50[4]; char p5[0xA80 - 0xA54]; char mA80[4]; char p6[0xAC0 - 0xA84];
    f32 mAC0; f32 mAC4; f32 mAC8; char p7[0xD94 - 0xACC]; s32 mD94; char p8[0xDA4 - 0xD98]; u8 mDA4;
};
struct Self { char p0[0x5C]; s32 m5C; s32 m60; s32 m64; s32 m68; char p1[4]; char m70[4]; };
extern "C" {
O* func_00164070(void* self);
C_0084A2C0 func_000DB420(void* a, void* b);
f32 func_001F96E0(void* a, void* b);
s32 func_00278A50(O* o);
void func_0037F060(O* o, s32 id, s32 b, s32 c, f32 f);
void func_0037F180(O* o, s32 a);
void func_0037E600(O* o, s32 a);
void func_00380570(O* o, s32 a, s32 b);
}
extern "C" void func_00385370(Self* self) {
    O* o = func_00164070(self);
    self->m5C = 0;
    self->m60 = 0;
    self->m64 = 0;
    func_000DB420(o->mA80, &o->mAC0);
    f32 d = func_001F96E0(o->mA80, o->mA50);
    switch (o->mD94) {
    case 0: case 3:
        if (o->mA18 != 0 && func_00278A50(o) != 0) self->m68 = o->mDA4;
        else self->m68 = 0;
        func_000DB420(self->m70, o->m520);
        {
            s32 z = 0;
            if (o->mAC0 == 0.0f && o->mAC8 == 0.0f) z = 1;
            if (o->mA48 == 0) {
                if (d > 0.0f) {
                    if (!z) func_0037F060(o, 0xB, 0, 1, 0.2f);
                    else if (z) func_0037F060(o, 8, 0, 1, 0.2f);
                } else {
                    if (!z) func_0037F060(o, 0xC, 0, 1, 0.2f);
                    else if (z) func_0037F060(o, 8, 0, 1, 0.2f);
                }
            } else {
                o->mD94 = 1;
                func_0037F060(o, 8, 0, 1, 0.2f);
                o->mA14 = 1;
            }
        }
        break;
    case 1:
        o->mA14 = 1;
        func_0037F060(o, 8, 1, 1, 0.2f);
        break;
    case 2:
        func_0037F180(o, 1);
    case 4:
        o->mA14 = 1;
        func_0037F060(o, 8, 1, 1, 0.2f);
        break;
    }
    func_0037E600(o, 0);
    o->mA2C = 1;
    o->mA34 = 1;
    o->mA1C = 1;
    if (!func_00278A50(o)) func_00380570(o, 0x43FAE, 0);
}
