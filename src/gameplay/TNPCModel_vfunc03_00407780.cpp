#include "common.h"
struct E { char p[8]; float f8; };
struct P { E* e; int x; };
struct T { unsigned char a; char p[11]; };
struct W { int w; char p[8]; };
extern T D_00763874[];
extern W D_00763878[];
struct S {
    char p0[0x238]; P* arr; char q[4]; int idx; float f244; char p1[0xC]; unsigned char b254; char p2[7];
    int idx2; float f260; float f264;
};
extern "C" void func_00407B00(S* s, int w);
static inline bool chk(S* s) {
    if (s->idx < 0) return true;
    if (s->b254 == 1) return false;
    float f1 = s->arr[s->idx].e->f8 - 1.0f;
    if (f1 < 0.0f) f1 = 0.0f;
    if (f1 <= s->f244) return true; return false;
}
extern "C" void TNPCModel_vfunc03(S* s, float dt) {
    if (s->idx >= 0) {
        float f1 = s->arr[s->idx].e->f8 - 1.0f;
        if (f1 < 0.0f) f1 = 0.0f;
        if (f1 != 0.0f) {
            float f0 = s->f244 + dt;
            s->f244 = f0;
            if (f1 < f0) {
                if (s->b254 == 1) s->f244 = f0 - f1;
                else s->f244 = f1;
            }
        }
    }
    float g = 0.0f + s->f260 + s->f264 * dt;
    s->f260 = g;
    if (1.0f < g) s->f260 = 1.0f;
    if (s->f260 < 0.0f) s->f260 = 0.0f;
    int i2 = s->idx2;
    if (i2 >= 0) {
        if (!D_00763874[i2].a) {
            int w = D_00763878[i2].w;
            if (w != 0) {
                bool c = chk(s);
                if (c) func_00407B00(s, w);
            }
        }
    }
}
/* TNPCModel_vfunc03 was func_00407780 (address 0x00407780); evidence: analysis/naming/names.csv */
