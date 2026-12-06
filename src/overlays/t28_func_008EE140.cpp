#include "common.h"
struct P {
    u8 pad0[0xC];
    f32 fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34;
};
extern "C" char D_00975A18[];
extern "C" char D_00975A28[];
extern "C" char D_00975A38[];
extern "C" char D_00975A48[];
extern "C" char D_00975A60[];
extern "C" char D_00975A70[];
extern "C" char D_00975A88[];
extern "C" char D_00975A98[];
extern "C" char D_00975AA0[];
extern "C" char D_00975AB0[];
extern "C" char D_00975AC0[];
extern "C" f32 ScriptTable_GetFloat(P* self, void* params, const char* name, f32 def);
extern "C" void CNutsDarkFloatCannon_vfunc00_ENM_NIGH(P* self, void* params) {
    self->fC = ScriptTable_GetFloat(self, params, D_00975A18, 3.0f);
    self->f10 = ScriptTable_GetFloat(self, params, D_00975A28, 1.0f);
    self->f14 = (s32)(182.04443359375f * ScriptTable_GetFloat(self, params, D_00975A38, 5.0f));
    self->f18 = (s32)(182.04443359375f * ScriptTable_GetFloat(self, params, D_00975A48, 1.0f));
    self->f1C = -ScriptTable_GetFloat(self, params, D_00975A60, 7.0f);
    if (self->f1C > 0.0f) self->f1C *= -1.0f;
    self->f20 = -ScriptTable_GetFloat(self, params, D_00975A70, 0.5f);
    if (self->f20 > 0.0f) self->f20 *= -1.0f;
    self->f28 = ScriptTable_GetFloat(self, params, D_00975A88, 1.0f);
    self->f24 = ScriptTable_GetFloat(self, params, D_00975A98, 1.0f);
    self->f2C = ScriptTable_GetFloat(self, params, D_00975AA0, 4.0f);
    self->f30 = ScriptTable_GetFloat(self, params, D_00975AB0, 3.0f);
    self->f34 = ScriptTable_GetFloat(self, params, D_00975AC0, 1.0f);
}
