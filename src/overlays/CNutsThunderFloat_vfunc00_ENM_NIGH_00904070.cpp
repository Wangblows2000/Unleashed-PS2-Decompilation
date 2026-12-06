#include "common.h"
extern "C" {
extern char D_009779F8[];
extern char D_00977A08[];
extern char D_00977A18[];
extern char D_00977A28[];
extern char D_00977A40[];
extern char D_00977A50[];
extern char D_00977A60[];
extern char D_00977A78[];
extern char D_00977A88[];
extern char D_00977A90[];
extern char D_00977AA0[];
extern char D_00977AB0[];
extern char D_00977AC0[];
f32 ScriptTable_GetFloat(void* self, void* src, const char* name, f32 def);
}
struct P_00904070 {
    u8 pad0[0xC];
    f32 f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
};
extern "C" void CNutsThunderFloat_vfunc00_ENM_NIGH(P_00904070* p, void* src) {
    p->f0C = ScriptTable_GetFloat(p, src, D_009779F8, 3.0f);
    p->f10 = ScriptTable_GetFloat(p, src, D_00977A08, 1.0f);
    p->f14 = (f32)(s32)(182.04443359375f * ScriptTable_GetFloat(p, src, D_00977A18, 5.0f));
    p->f18 = (f32)(s32)(182.04443359375f * ScriptTable_GetFloat(p, src, D_00977A28, 1.0f));
    p->f1C = -ScriptTable_GetFloat(p, src, D_00977A40, 7.0f);
    if (p->f1C > 0.0f) p->f1C = p->f1C * -1.0f;
    p->f20 = ScriptTable_GetFloat(p, src, D_00977A50, 5.0f);
    p->f24 = -ScriptTable_GetFloat(p, src, D_00977A60, 0.5f);
    if (p->f24 > 0.0f) p->f24 = p->f24 * -1.0f;
    p->f28 = ScriptTable_GetFloat(p, src, D_00977A78, 1.0f);
    p->f2C = ScriptTable_GetFloat(p, src, D_00977A88, 1.0f);
    p->f30 = ScriptTable_GetFloat(p, src, D_00977A90, 1.0f);
    p->f34 = ScriptTable_GetFloat(p, src, D_00977AA0, 4.0f);
    p->f38 = ScriptTable_GetFloat(p, src, D_00977AB0, 3.0f);
    p->f3C = ScriptTable_GetFloat(p, src, D_00977AC0, 1.0f);
}
