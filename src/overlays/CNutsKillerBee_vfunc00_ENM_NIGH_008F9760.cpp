#include "common.h"
extern "C" {
extern char D_00976900[];
extern char D_00976910[];
extern char D_00976920[];
extern char D_00976930[];
extern char D_00976940[];
extern char D_00976960[];
extern char D_00976978[];
extern char D_00976988[];
extern char D_00976998[];
extern char D_009769A0[];
extern char D_009769B0[];
extern char D_009769C0[];
extern char D_009769D0[];
extern char D_009769E0[];
f32 ScriptTable_GetFloat(void* self, void* src, const char* name, f32 def);
}
struct P_008F9760 {
    u8 pad0[0xC];
    f32 f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40;
};
extern "C" void CNutsKillerBee_vfunc00_ENM_NIGH(P_008F9760* p, void* src) {
    p->f0C = ScriptTable_GetFloat(p, src, D_00976900, 8.0f);
    p->f10 = (f32)(s32)(182.04443359375f * ScriptTable_GetFloat(p, src, D_00976910, 5.0f));
    p->f14 = -ScriptTable_GetFloat(p, src, D_00976920, 7.0f);
    if (p->f14 > 0.0f) p->f14 = p->f14 * -1.0f;
    p->f18 = ScriptTable_GetFloat(p, src, D_00976930, 4.0f);
    p->f1C = ScriptTable_GetFloat(p, src, D_00976940, 30.0f);
    p->f20 = ScriptTable_GetFloat(p, src, D_00976960, 40.0f);
    p->f24 = ScriptTable_GetFloat(p, src, D_00976978, 20.0f);
    p->f28 = ScriptTable_GetFloat(p, src, D_00976988, 40.0f);
    p->f2C = ScriptTable_GetFloat(p, src, D_00976998, 8.0f);
    p->f30 = ScriptTable_GetFloat(p, src, D_009769A0, 10.0f);
    p->f34 = ScriptTable_GetFloat(p, src, D_009769B0, 16.0f);
    p->f38 = ScriptTable_GetFloat(p, src, D_009769C0, 20.0f);
    p->f3C = ScriptTable_GetFloat(p, src, D_009769D0, 4.0f);
    p->f40 = ScriptTable_GetFloat(p, src, D_009769E0, 1.0f);
}
