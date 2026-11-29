#include "common.h"
struct P { u8 p[0x4C]; f32 f4C; u8 p50[4]; f32 f54; f32 f58; };
struct S {
    u8 p0[0x594]; void* p594;
    u8 p598[0xA04 - 0x598]; s32 iA04;
    u8 pA08[0x1128 - 0xA08]; f32 f1128;
    u8 p112C[0x1168 - 0x112C]; s32 i1168;
    u8 p116C[0x1194 - 0x116C]; s32 i1194;
};
extern "C" void func_0039C140(void*, s32);
extern "C" P* func_002EEFB0();
extern "C" void func_009131A0(S* s, u32 n) {
    s->f1128 = 0.5f;
    s->i1194 = 1;
    s->i1168 = 0;
    switch (n) {
    case 1:
        func_0039C140(s->p594, 2);
        s->f1128 = 0.7f;
        break;
    case 2:
        func_0039C140(s->p594, 2);
        s->f1128 = 0.7f;
        break;
    case 3:
        func_0039C140(s->p594, 3);
        s->f1128 = 0.7f;
        break;
    case 4:
        func_0039C140(s->p594, 3);
        s->f1128 = 0.7f;
        break;
    case 0:
        func_0039C140(s->p594, 3);
        break;
    case 7:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        break;
    case 8:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        s->i1194 = 1;
        break;
    case 10:
        func_0039C140(s->p594, 2);
        s->i1194 = 1;
        s->f1128 = 0.6f;
        break;
    case 9:
        func_0039C140(s->p594, 2);
        s->i1194 = 1;
        s->f1128 = 0.7f;
        break;
    case 14:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        break;
    case 15:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        break;
    case 13:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        break;
    case 18:
        func_0039C140(s->p594, 2);
        s->f1128 = func_002EEFB0()->f58;
        break;
    case 19:
        func_0039C140(s->p594, 3);
        s->i1168 = 1;
        break;
    case 20:
        func_0039C140(s->p594, 3);
        s->i1168 = 1;
        break;
    case 16:
        func_0039C140(s->p594, 2);
        s->i1194 = 0;
        if (s->iA04 == 0) s->f1128 = func_002EEFB0()->f4C;
        else s->f1128 = func_002EEFB0()->f54;
        break;
    case 17:
        func_0039C140(s->p594, 2);
        s->i1194 = 0;
        if (s->iA04 == 0) s->f1128 = func_002EEFB0()->f4C;
        else s->f1128 = func_002EEFB0()->f54;
        break;
    case 12:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        break;
    case 5:
        func_0039C140(s->p594, 2);
        s->i1194 = 0;
        break;
    case 6:
        func_0039C140(s->p594, 2);
        s->i1194 = 0;
        break;
    case 11:
        func_0039C140(s->p594, 2);
        s->i1168 = 1;
        break;
    }
}
