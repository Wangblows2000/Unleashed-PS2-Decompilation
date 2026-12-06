#include "common.h"
extern "C" void func_000D6700(int);
extern "C" void func_000D6C10(int);
extern "C" void func_000DBEB0(void*);
extern "C" void NNhkMotionObject_vfunc03(char* p) {
    if (*(int*)(p + 0x1C)) { func_000D6700(*(int*)(p + 0x1C)); *(int*)(p + 0x1C) = 0; }
    if (*(int*)(p + 0x80)) { func_000D6700(*(int*)(p + 0x80)); *(int*)(p + 0x80) = 0; }
    if (*(int*)(p + 0x38)) { func_000D6C10(*(int*)(p + 0x38)); *(int*)(p + 0x38) = 0; }
    if (*(int*)(p + 0x3C)) { func_000D6C10(*(int*)(p + 0x3C)); *(int*)(p + 0x3C) = 0; }
    if (*(int*)(p + 0x40)) { func_000D6C10(*(int*)(p + 0x40)); *(int*)(p + 0x40) = 0; }
    func_000DBEB0(p);
}
/* NNhkMotionObject_vfunc03 was func_0025EC80 (address 0x0025EC80); evidence: analysis/naming/names.csv */
