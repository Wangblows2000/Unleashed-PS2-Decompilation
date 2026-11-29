#include "common.h"
class O4E;
typedef void (O4E::*PM)();
struct E30 { char* n0; char pad[0x24]; char* n28; void* m; };
struct X3B { char* n0; char pad[0x20]; void* m; };
class O4E {
public:
    char pad[0x3B0]; X3B x; char pad2[0x3E0 - 0x3D8]; E30 e[3]; char pad3[0x674 - 0x470]; f32 m674; s32 m678; char pad4[0x690 - 0x67C]; f32 m690;
    char pad5[0x7B8 - 0x694]; PM m7B8; PM m7C4;
};
extern "C" char D_00814450[];
extern "C" int D_008144A0[];
extern "C" int D_008144A4[];
extern "C" int func_00217440(void* m, char* a, char* b);
extern "C" int func_00217530(void* m, char* a, char* b);
extern "C" void func_002178B0(void* m, char* a);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_004ECCD0(O4E* s) {
    bool done = false;
    for (int i = 0; i < 3; i++) {
        E30* e = &s->e[i];
        if (func_00217440(e->m, e->n0, D_00814450)) {
            if (func_00217530(e->m, e->n0, D_00814450)) func_002178B0(e->m, e->n0);
        }
        if (func_00217440(e->m, e->n28, D_00814450)) {
            if (func_00217530(e->m, e->n28, D_00814450)) func_002178B0(e->m, e->n28);
        }
    }
    X3B* x = &s->x;
    if (func_00217530(x->m, x->n0, D_00814450)) {
        func_002178B0(x->m, x->n0);
        done = true;
    }
    if (s->m678 > 0) {
        if (!(s->m674 < 16.0f)) {
            if (s->m678 == 1) {
                func_002C5C30(D_008144A0[0], 0, 0, 0);
            } else {
                func_002C5C30(D_008144A4[0], 0, 0, 0);
            }
            s->m678--;
            s->m674 = 0.0f;
        }
        s->m674 += s->m690;
    }
    if (done) {
        s->m7B8 = s->m7C4;
        s->m7C4 = 0;
    }
}
