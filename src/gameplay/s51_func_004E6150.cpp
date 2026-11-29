#include "common.h"
struct V3 { f32 x, y, z; };
struct E { f32 x, y, z; };
struct G { char p[0x4C]; int n; char q[8]; E v[32]; };
extern G* D_008739A0;
extern "C" void func_001F97A0(V3*, void*);
extern "C" void func_004E6150(void* a) {
    if (D_008739A0) {
        V3 t;
        func_001F97A0(&t, a);
        E* e = &D_008739A0->v[D_008739A0->n];
        e->x = t.x; e->y = t.y; e->z = t.z;
        D_008739A0->n++;
        if (D_008739A0->n >= 0x20) D_008739A0->n = 0x1F;
    }
}
