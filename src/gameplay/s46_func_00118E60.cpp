#include "common.h"
struct O { char p0[0x34]; s32 lo; };
struct T { s32 e; char* p; };
extern "C" T* func_00157790(O* o, s32 i);
extern "C" T* func_00157770(O* o);
extern "C" void func_00117960(void* p);
extern "C" void func_001179D0(void* p, s32 a, void* b);
extern "C" void func_0014C190(void* p);
extern "C" s32 sq_throwerror(O* o, char* s);
extern s32 D_00872DC0;
extern char D_007AAB90[];
extern "C" s32 sq_clear(O* o, s32 idx) {
    T* t = idx >= 0 ? func_00157790(o, idx + o->lo - 1) : func_00157770(o);
    switch (t->e) {
    case 0x0A000020:
        func_0014C190(t->p);
        break;
    case 0x08000040: {
        char* q = t->p;
        func_001179D0(q + 0x18, 0, &D_00872DC0);
        func_00117960(q);
        break;
    }
    default:
        return sq_throwerror(o, D_007AAB90);
    }
    return 0;
}
/* sq_clear was func_00118E60 (address 0x00118E60); evidence: analysis/naming/names.csv */
