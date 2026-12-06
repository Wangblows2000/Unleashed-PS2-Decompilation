#include "common.h"
extern "C" void func_000D2760(void*, s32);
extern "C" void func_002FEF90(void*, s32);
extern "C" void func_000D6BF0(void*);
static inline void d1(char* t) { if (t) func_002FEF90(t, 0); }
static inline void d0(char* t) { if (t) d1(t); }
extern "C" void boost_detail_sp_counted_impl_p_CFontConverseGroup_vfunc01(char* self) {
    char* p = *(char**)(self + 0x18);
    if (p) {
        func_000D2760(p + 0x10, -1);
        d0(p + 4);
        func_000D6BF0(p);
    }
}
/* boost_detail_sp_counted_impl_p_CFontConverseGroup_vfunc01 was func_002FDEB0 (address 0x002FDEB0); evidence: analysis/naming/names.csv */
