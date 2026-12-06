#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_000DBEB0(void* t);
extern "C" void NNOptMotionObject_vfunc03(char* t) {
    if (*(void**)(t + 0xF8)) { func_000D6700(*(void**)(t + 0xF8)); *(void**)(t + 0xF8) = 0; }
    if (*(void**)(t + 0xF4)) { func_000D6700(*(void**)(t + 0xF4)); *(void**)(t + 0xF4) = 0; }
    if (*(void**)(t + 0xF0)) { func_000D6700(*(void**)(t + 0xF0)); *(void**)(t + 0xF0) = 0; }
    func_000DBEB0(t);
}
/* NNOptMotionObject_vfunc03 was func_0039C7D0 (address 0x0039C7D0); evidence: analysis/naming/names.csv */
