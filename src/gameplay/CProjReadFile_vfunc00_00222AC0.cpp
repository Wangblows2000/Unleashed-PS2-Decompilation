#include "common.h"
extern "C" void* func_000E3FD0(void* a, s32 b);
extern "C" void* func_000E4140(void* a);
extern "C" void func_000E4060(void* a);
extern "C" void* CProjReadFile_vfunc00(void* a, void* b) {
    void* s1;
    void* s0 = func_000E3FD0(b, 1);
    if (s0 == 0) {
        return 0;
    }
    s1 = func_000E4140(s0);
    func_000E4060(s0);
    return s1;
}
/* CProjReadFile_vfunc00 was func_00222AC0 (address 0x00222AC0); evidence: analysis/naming/names.csv */
