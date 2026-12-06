#include "common.h"
struct S {
    char pad[0xC];
    f32 f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
};
extern "C" char D_007EE028[], D_007EE040[], D_007EE058[], D_007EE070[], D_007EE080[], D_007EE090[], D_007EE0A0[];
extern "C" char D_007EE0B0[], D_007EE0C0[], D_007EE0D0[], D_007EE0E0[], D_007EE0E8[], D_007EE100[];
extern "C" f32 func_002A3640(f32 d, S* s, void* p, char* name);
extern "C" void CNutsBraveHeart_vfunc00(S* self, void* p) {
    self->f0C = func_002A3640(3.0f, self, p, D_007EE028);
    self->f10 = func_002A3640(3.0f, self, p, D_007EE040);
    self->f14 = (f32)(s32)(182.04444f * func_002A3640(5.0f, self, p, D_007EE058));
    self->f18 = -func_002A3640(7.0f, self, p, D_007EE070);
    if (self->f18 > 0.0f) self->f18 = self->f18 * -1.0f;
    self->f1C = func_002A3640(5.0f, self, p, D_007EE080);
    self->f20 = func_002A3640(20.0f, self, p, D_007EE090);
    self->f24 = func_002A3640(20.0f, self, p, D_007EE0A0);
    self->f28 = func_002A3640(20.0f, self, p, D_007EE0B0);
    self->f2C = func_002A3640(20.0f, self, p, D_007EE0C0);
    self->f30 = func_002A3640(1.0f, self, p, D_007EE0D0);
    self->f34 = func_002A3640(1.0f, self, p, D_007EE0E0);
    self->f38 = func_002A3640(4.0f, self, p, D_007EE0E8);
    self->f3C = func_002A3640(1.0f, self, p, D_007EE100);
}
/* CNutsBraveHeart_vfunc00 was func_00386D60 (address 0x00386D60); evidence: analysis/naming/names.csv */
