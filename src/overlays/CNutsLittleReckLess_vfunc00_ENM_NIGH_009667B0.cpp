#include "common.h"
extern "C" {
extern char D_00981AD8[];
extern char D_00981AE8[];
extern char D_00981AF8[];
extern char D_00981B10[];
extern char D_00981B20[];
extern char D_00981B30[];
extern char D_00981B40[];
extern char D_00981B50[];
extern char D_00981B60[];
extern char D_00981B70[];
extern char D_00981B80[];
extern char D_00981B90[];
extern char D_00981B98[];
extern char D_00981BB0[];
f32 ScriptTable_GetFloat(void* self, void* src, const char* name, f32 def);
}
struct P_009667B0 {
    u8 pad0[0xC];
    f32 f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40;
};
extern "C" void CNutsLittleReckLess_vfunc00_ENM_NIGH(P_009667B0* p, void* src) {
    p->f0C = ScriptTable_GetFloat(p, src, D_00981AD8, 8.0f);
    p->f10 = ScriptTable_GetFloat(p, src, D_00981AE8, 6.0f);
    p->f14 = (f32)(s32)(182.04443359375f * ScriptTable_GetFloat(p, src, D_00981AF8, 10.0f));
    p->f18 = (f32)(s32)(182.04443359375f * ScriptTable_GetFloat(p, src, D_00981B10, 5.0f));
    p->f1C = -ScriptTable_GetFloat(p, src, D_00981B20, 7.0f);
    if (p->f1C > 0.0f) p->f1C = p->f1C * -1.0f;
    p->f20 = ScriptTable_GetFloat(p, src, D_00981B30, 2.0f);
    p->f24 = ScriptTable_GetFloat(p, src, D_00981B40, 1.0f);
    p->f28 = ScriptTable_GetFloat(p, src, D_00981B50, 15.0f);
    p->f2C = ScriptTable_GetFloat(p, src, D_00981B60, 3.0f);
    p->f30 = ScriptTable_GetFloat(p, src, D_00981B70, 5.0f);
    p->f34 = ScriptTable_GetFloat(p, src, D_00981B80, 70.0f);
    p->f38 = ScriptTable_GetFloat(p, src, D_00981B90, 10.0f);
    p->f3C = ScriptTable_GetFloat(p, src, D_00981B98, 4.0f);
    p->f40 = ScriptTable_GetFloat(p, src, D_00981BB0, 2.0f);
}
