#include "common.h"
class S { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual s32 v3(); };
struct B64 { char b[0x40]; };
struct O { char p[0x30]; char m[0x40]; char n[0x10]; };
extern "C" void func_001FA500(void*, s32, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void CMatrixNodeNormal_vfunc01(char* o, void* unused, S* s) {
    if (s) {
        B64 t;
        func_001FA500(&t, s->v3(), o + 0x30);
        func_001FA490(o + 0x70, &t);
    } else {
        func_001FA490(o + 0x70, o + 0x30);
    }
}
/* CMatrixNodeNormal_vfunc01 was func_002146E0 (address 0x002146E0); evidence: analysis/naming/names.csv */
