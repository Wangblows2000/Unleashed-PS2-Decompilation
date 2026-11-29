#include "common.h"
struct E_00989A10 { f32 a; f32 b; f32 c; f32 d; s32 e; s32 f; char n1[0x20]; char n2[0x20]; };
struct T_00989A10 { E_00989A10 e[3]; };
struct O_00989A10 {
    u8 u0[0x9EC]; s32 u9EC; u8 p0[0xAE0 - 0x9F0]; s32 uAE0; s32 uAE4; u8 p1[0xAEC - 0xAE8]; s32 uAEC;
    f32 uAF0; f32 uAF4; f32 uAF8; f32 uAFC; u8 uB00[0x20]; u8 uB20[0x20];
};
extern "C" void func_006819D8(void*, const char*);
extern "C" s32 func_00989A10(O_00989A10* s, T_00989A10 t) {
    s->uAE0 = 1;
    func_006819D8(s->uB00, t.e[s->u9EC - 1].n1);
    func_006819D8(s->uB20, t.e[s->u9EC - 1].n2);
    s->uAF0 = t.e[s->u9EC - 1].a;
    s->uAF4 = t.e[s->u9EC - 1].b;
    s->uAF8 = t.e[s->u9EC - 1].c;
    s->uAFC = t.e[s->u9EC - 1].d;
    s->uAEC = t.e[s->u9EC - 1].e;
    s->uAE4 = t.e[s->u9EC - 1].f;
    return 1;
}
