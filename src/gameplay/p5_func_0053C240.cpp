#include "common.h"
/* Library code: matches only with -Cpp_exceptions on (same as 0x00539ED0); that flag suppresses the tail call. */
extern "C" void func_00548D60(void* a, void* b, s32 c);
extern "C" void hkVtableClassRegistry_vfunc04(u8* self, void** p) {
    func_00548D60(self + 8, *p, 0);
}
/* hkVtableClassRegistry_vfunc04 was func_0053C240 (address 0x0053C240); evidence: analysis/naming/names.csv */
