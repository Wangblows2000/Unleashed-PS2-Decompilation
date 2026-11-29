#include "common.h"
extern "C" int func_003D7DA0(void* p, const char* s);
extern char D_007F7360[]; extern char D_007F7370[]; extern char D_007F7380[]; extern char D_007F7390[];
struct S {
    char p0[0x1A0]; int mode; char p1[4]; int a; int b; char p2[4]; int flag; char sub[0x60];
    unsigned char c218; char p3[3]; int v21C; float f220; float f224; char p4[4]; float f22C;
    unsigned n230; int n234; int r238; int r23C; int r240; int r244;
};
extern "C" void func_004115D0(S* s) {
    s->v21C = 0;
    if (s->b < 0) {
        s->f22C = -1.0f;
    } else {
        s->f22C = (float)s->b / 360.0f;
        s->n234 = s->b / 360;
        s->n230 = s->a / 360;
    }
    if (s->flag) { s->f22C = 10.0f; s->n234 = 10; s->n230 = 0; }
    float f = (float)s->a / 360.0f;
    switch (s->mode) {
    case 0:
        s->c218 = 0;
        s->f220 = f - (float)s->n230;
        break;
    case 1:
        s->c218 = 1;
        f -= (float)s->n230;
        s->f220 = 1.0f - f;
        break;
    }
    s->f224 = (float)s->a / (float)s->b;
    s->r238 = func_003D7DA0(s->sub, D_007F7360);
    s->r23C = func_003D7DA0(s->sub, D_007F7370);
    s->r240 = func_003D7DA0(s->sub, D_007F7380);
    s->r244 = func_003D7DA0(s->sub, D_007F7390);
}
