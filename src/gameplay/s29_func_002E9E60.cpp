#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_000D6BF0(void*);
static inline void st(char* q) { if (q) *(void**)(q + 0xC) = D_0084A2C0; }
static inline void dt(char* o) {
    st(o + 0x20);
    st(o + 0x10);
    st(o);
}
extern "C" void CVector_Destruct55(char* p) {
    char* o = *(char**)(p + 0x18);
    if (o) {
        dt(o);
        func_000D6BF0(o);
    }
}
/* CVector_Destruct55 was func_002E9E60 (address 0x002E9E60); evidence: analysis/naming/names.csv */
