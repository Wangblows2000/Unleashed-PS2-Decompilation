#include "common.h"
struct Loc { char b[0x80]; };
struct O { char pad[0x184]; f32 a; f32 b; int cur; int m; };
struct P { int k; char pad[0xC]; f32 f; };
extern "C" void* D_00872D94;
extern "C" f32 D_008709B4;
extern "C" void func_00389480(Loc*);
extern "C" P* func_001106F0(void*, int, Loc*);
extern "C" void func_00389200(O*, Loc*, int, f32);
extern "C" void func_00389520(void*, void*, void*, int, f32);
extern "C" void CLCubeMovable_vfunc01(O* t, int key) {
    if (D_00872D94) {
        Loc loc;
        func_00389480(&loc);
        P* p = func_001106F0(D_00872D94, key, &loc);
        if (p) {
            if (t->cur != p->k) func_00389200(t, &loc, p->k, p->f);
        } else if (t->cur != -1) {
            func_00389200(t, &loc, -1, 1.0f);
        }
        if (!(t->b <= 0.0f) && !(t->b <= t->a)) {
            t->a = t->a + D_008709B4;
            f32 r = t->a / t->b;
            if (!(r <= 1.0f)) r = 1.0f;
            func_00389520((char*)t + 0x104, (char*)t + 4, (char*)t + 0x84, t->m, r);
        }
    }
}
/* CLCubeMovable_vfunc01 was func_003890C0 (address 0x003890C0); evidence: analysis/naming/names.csv */
