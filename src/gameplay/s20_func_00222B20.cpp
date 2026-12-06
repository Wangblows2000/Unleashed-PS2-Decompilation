#include "common.h"
extern "C" void* func_000E3FD0(void* p, int f);
extern "C" void* func_000E4140(void* p);
extern "C" int func_000E40A0(void* a, void* b, void* c);
extern "C" void func_000E4060(void* p);
extern "C" int CProjReadFile_vfunc01(void* u, void* a, void* b) {
    void* h = func_000E3FD0(b, 1);
    if (!h) return 0;
    u8 r = func_000E40A0(a, h, func_000E4140(h)) != 0;
    func_000E4060(h);
    return r > 0;
}
/* CProjReadFile_vfunc01 was func_00222B20 (address 0x00222B20); evidence: analysis/naming/names.csv */
