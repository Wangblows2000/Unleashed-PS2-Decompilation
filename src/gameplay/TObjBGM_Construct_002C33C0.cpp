#include "common.h"
extern "C" void TObject_Construct(void*);
extern "C" void func_000E5580(void*, int);
extern "C" void func_000E4880(void*);
extern "C" void func_002C3570(void*);
class UnkVirt_002C33C0 { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual int v7(s8);
 virtual void v8(); virtual int v9(s8); };
extern "C" UnkVirt_002C33C0* func_002C3480(void*);
extern char D_00852D80[];
struct T { char p0[0x1C]; void* f1C; s8 b20; char p1[0x40 - 0x21]; int f40; char p2[0x54 - 0x44]; int f54, f58, f5C; char p3[0x148 - 0x60]; int f148; char p4[4]; int f150; };
extern "C" T* TObjBGM_Construct(T* t, int a1, s8 b, int c) {
    TObject_Construct(t);
    t->f1C = D_00852D80;
    t->f40 = 0; t->f54 = 0; t->f58 = 0; t->f5C = 0;
    t->f148 = c;
    t->f150 = -1;
    func_000E5580(t, 0);
    t->b20 = b;
    UnkVirt_002C33C0* o = func_002C3480(t);
    if (!o) return t;
    if (!o->v9(t->b20)) func_000E4880(t); else func_002C3570(t);
    return t;
}
/* TObjBGM_Construct was func_002C33C0 (address 0x002C33C0); evidence: analysis/naming/names.csv */
