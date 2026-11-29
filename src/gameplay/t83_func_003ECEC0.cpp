#include "common.h"
struct Mgr3ECEC0 { u8 on; char p1[3]; void* snd; };
extern "C" Mgr3ECEC0* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_008914F0[];
extern "C" void func_002C2510(void* o);
extern "C" void func_002C2570(void* o, int f);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_002C4FC0(void* s, s32 id, s32 a, s32 b, s32 c, s32 d);
inline Mgr3ECEC0* getMgr() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008914F0);
            D_00872C2C = 1;
        }
        D_00873264 = (Mgr3ECEC0*)D_00874A00;
    }
    return D_00873264;
}
struct S3ECEC0 { f32 f0; s8 c4; u8 b5; };
extern "C" void func_003ED0A0(S3ECEC0* s, s32 v);
extern "C" void func_003ECEC0(S3ECEC0* s) {
    if (s->b5 == 1 && s->f0 > 0.0f) {
        if (s->c4 < 2) {
            func_003ED0A0(s, ++s->c4);
            Mgr3ECEC0* m = getMgr();
            if (m && m->on && m->snd) func_002C4FC0(m->snd, 0x4A06A9, 100, 0, 1, 0);
        }
        return;
    }
    s->c4 = 0;
    func_003ED0A0(s, *(volatile s8*)&s->c4);
    s->b5 = 0;
}
