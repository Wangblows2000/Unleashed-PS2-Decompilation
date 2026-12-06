#include "common.h"
extern "C" void func_00552AF0(void*, void*, s32, s32);
extern "C" char D_0084AE90[];
extern "C" char D_0085DB50[];
extern "C" char D_0085D730[];
extern "C" void* D_00872F58[];
struct Obj { void* vt; u16 size; };
static inline void d0(Obj* p) { if (p) { p->vt = D_0084AE90; } }
static inline void d1(Obj* p) { if (p) { p->vt = D_0085DB50; d0(p); } }
extern "C" Obj* hkBaseObject_Construct11(Obj* p, s16 flag) {
    if (p) {
        p->vt = D_0085D730;
        d1(p);
        if (flag > 0) {
            func_00552AF0(D_00872F58[0], p, p->size, 0x17);
        }
    }
    return p;
}
/* hkBaseObject_Construct11 was func_0053CAF0 (address 0x0053CAF0); evidence: analysis/naming/names.csv */
