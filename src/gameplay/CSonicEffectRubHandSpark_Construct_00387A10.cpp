#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void TObject_Construct(void*, void*);
extern "C" void TMainTask_Destruct();
extern char D_00877120[];
extern char D_00890D20[];
extern char D_00872C48;
extern void* D_00872CD8;
extern char D_00853060[], D_00855940[];
static inline void* getS() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890D20);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 0x11);
}
struct T { char p[4]; unsigned short h4; char q[0x16]; void* vt; int f20; int f24; char b28; char r[3]; int f2c; int f30; };
extern "C" T* CSonicEffectRubHandSpark_Construct(T* t, int a) {
    TObject_Construct(t, getS());
    t->vt = D_00853060;
    t->f20 = a;
    t->h4 |= 8;
    t->vt = D_00855940;
    t->b28 = 0;
    t->f2c = -1;
    t->f30 = 0;
    return t;
}
/* CSonicEffectRubHandSpark_Construct was func_00387A10 (address 0x00387A10); evidence: analysis/naming/names.csv */
