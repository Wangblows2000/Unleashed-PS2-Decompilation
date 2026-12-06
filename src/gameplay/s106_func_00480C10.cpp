#include "common.h"
extern "C" u8 D_0085A670[];
extern "C" u8 D_0085A6C0[];
extern "C" void* D_0087381C;
struct M { char b[0x28]; };
struct N { char b[8]; };
struct K { char b[4]; };
struct O { void* vt; char pad[8]; M m; void* vt2; void* f38; void* f3c; void* f40; void* f44; N n; void* f50; K k; };
extern "C" void func_003206F0(void*);
extern "C" void CMessageActor_Construct(M*);
extern "C" void func_000E57E0(N*);
extern "C" void func_000FD090(K*);
extern "C" void* func_002159C0();
extern "C" void func_00109ED0(void*, M*);
extern "C" void func_000E1FE0(int);
extern "C" void* func_000E57D0(void*, int);
extern "C" void func_000E57C0(N*, void*);
extern "C" O* MSaveMain_Construct(O* p) {
    func_003206F0(p);
    CMessageActor_Construct(&p->m);
    p->vt = D_0085A670;
    p->vt2 = D_0085A6C0;
    p->f38 = 0;
    p->f3c = 0;
    func_000E57E0(&p->n);
    p->f50 = 0;
    func_000FD090(&p->k);
    M* s = (M*)p;
    if (p) s = &p->m;
    func_00109ED0(func_002159C0(), s);
    if (!D_0087381C) D_0087381C = p;
    func_000E1FE0(2);
    p->f40 = 0;
    p->f44 = 0;
    int tmp;
    func_000E57C0(&p->n, func_000E57D0(&tmp, 0));
    return p;
}
/* MSaveMain_Construct was func_00480C10 (address 0x00480C10); evidence: analysis/naming/names.csv */
