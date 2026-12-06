#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct G { s32 a; s32 b; u8 c; };
struct O { u8 p[0x1248]; s32 u1248; };
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" const CVector_KEEPER D_007C2DD0;
extern G D_0099DEC0[];
extern G D_0099DF30[];
extern "C" void func_0098E670(O* s, const void* pos, f32 t) {
    switch (s->u1248) {
    case 0:
        if (t >= 0.0f) {
        {
            G* g = D_0099DEC0;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
        }
            s->u1248++;
        }
        break;
    case 1:
        if (t >= 10.0f) {
        {
            CVector_KEEPER v(D_007C2DD0);
            G* g = D_0099DF30;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, &v, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
        }
            s->u1248++;
        }
        break;
    case 2:
        if (t >= 20.0f) {
        {
            CVector_KEEPER v(D_007C2DD0);
            G* g = D_0099DF30;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, &v, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
        }
            s->u1248++;
        }
        break;
    }
}
