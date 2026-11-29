#include "common.h"
struct V3 { f32 x, y, z; };
struct G { char p[0x54]; int a; char q[0x240]; f32 x, y, z; };
extern G* D_008739A0;
extern char D_0087F7B0[];
extern "C" int func_0010D330(void*);
extern "C" void func_001F97A0(V3*, void*);
extern "C" void func_004E6290(void* a) {
    if (func_0010D330(D_0087F7B0)) {
        if (D_008739A0) {
            V3 t;
            D_008739A0->a = 1;
            func_001F97A0(&t, a);
            G* g = D_008739A0;
            g->x = t.x; g->y = t.y; g->z = t.z;
        }
    }
}
