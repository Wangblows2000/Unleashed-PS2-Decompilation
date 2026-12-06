#include "common.h"
struct S92F890 { u8 p0[0x10]; f32 m[3][4]; s32 u40; };
extern "C" char D_0097C9D0[];
extern "C" char D_0097C9E8[];
extern "C" char D_0097CA10[];
extern "C" char D_0097CA20[];
extern "C" char D_0097C9F8[];
extern "C" char D_0097CA00[];
extern "C" char D_0097CA08[];
extern "C" f32 ScriptTable_GetNestedFloat(S92F890* s, void* a, const char* n, s32 b, const char* r, const char* c, f32 d);
extern "C" void CNutsFireChargePosition_vfunc00_ENM_NIGH(S92F890* s, void* a) {
    s->m[0][0] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097C9E8, D_0097C9F8, 0.0f);
    s->m[0][1] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097C9E8, D_0097CA00, 0.0f);
    s->m[0][2] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097C9E8, D_0097CA08, 0.0f);
    s->m[1][0] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097CA10, D_0097C9F8, 0.0f);
    s->m[1][1] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097CA10, D_0097CA00, 0.0f);
    s->m[1][2] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097CA10, D_0097CA08, 0.0f);
    s->m[2][0] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097CA20, D_0097C9F8, 0.0f);
    s->m[2][1] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097CA20, D_0097CA00, 0.0f);
    s->m[2][2] = ScriptTable_GetNestedFloat(s, a, D_0097C9D0, s->u40, D_0097CA20, D_0097CA08, 0.0f);
}
