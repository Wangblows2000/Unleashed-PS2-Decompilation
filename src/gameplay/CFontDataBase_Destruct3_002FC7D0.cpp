#include "common.h"
extern "C" u8 D_00853DE0[];
extern "C" u8 D_00853DD0[];
extern "C" void func_002FC8D0(void*);
extern "C" void func_002FCC20(void*, int);
extern "C" void func_002FCA60(void*, int);
extern "C" void func_000D6BF0(void*);
static inline void a2(char* x) { if (x) func_002FCC20(x, 0); }
static inline void a1(char* x) { if (x) a2(x); }
static inline void b2(char* x) { if (x) func_002FCA60(x, 0); }
static inline void b1(char* x) { if (x) b2(x); }
extern "C" void* CFontDataBase_Destruct3(char* p, short f) {
    if (p) {
        *(void**)p = D_00853DE0;
        func_002FC8D0(p);
        a1(p + 0x14);
        b1(p + 8);
        if (p) *(void**)p = D_00853DD0;
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
/* CFontDataBase_Destruct3 was func_002FC7D0 (address 0x002FC7D0); evidence: analysis/naming/names.csv */
