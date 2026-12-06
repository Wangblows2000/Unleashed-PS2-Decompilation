#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); int rc; };
extern "C" void func_00149E70(void*, void*);
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void func_00118E10();
extern "C" void func_001162C0();
extern "C" u8 D_0084B1E0[], D_0084B0A0[], D_0084B1B0[], D_0084B0C0[];
struct E8 { u32 flags; f32 pf; };
struct Src { char pad[0x1C]; RC* o1C; };
struct O { void* vt; int a4, a8, aC, a10; char* a14; RC* a18; RC* a1C; int a20, a24, a28; E8 e[1]; };
struct S { char pad[0x1C]; Src* o1C; char pad2[0x0C]; E8 e[1]; };
extern "C" O* SQInstance_Construct2(O* t, char* s2, S* s1, int s0) {
    t->vt = D_0084B1E0; t->a4 = 0; t->a8 = 0;
    t->vt = D_0084B0A0;
    t->vt = D_0084B1B0;
    t->vt = D_0084B0C0;
    __construct_array(t->e, (void*)func_00118E10, (void*)func_001162C0, 8, 1);
    t->a28 = s0;
    char* o = (char*)s1->o1C;
    t->a1C = (RC*)o;
    unsigned n = *(unsigned*)(o + 0x24);
    for (unsigned i = 0; i < n; i++) {
        E8* d = &t->e[i];
        if (d) {
            d->flags = s1->e[i].flags;
            d->pf = s1->e[i].pf;
            if (d->flags & 0x8000000) (*(RC**)&d->pf)->rc++;
        }
    }
    t->a20 = 0; t->a24 = 0;
    t->a1C->rc++;
    t->a18 = *(RC**)((char*)t->a1C + 0x18);
    t->aC = 0; t->a10 = 0; t->a14 = s2;
    func_00149E70(s2 + 0x3C, t);
    return t;
}
/* SQInstance_Construct2 was func_00122F60 (address 0x00122F60); evidence: analysis/naming/names.csv */
