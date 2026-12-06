#include "common.h"
extern "C" char* func_00213020(void*);
extern "C" void func_005F4430(void*);
extern "C" void func_005F4140(void*, void*, int);
extern "C" void func_001FDDE0(void*);
extern "C" void func_00214170(void*, int);
extern "C" void CAabbAndCastUnit_Destruct(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" u8 D_008501C0[];
extern "C" u8 D_0084A2C0[];
static inline int has(char* s0, int n) {
    int i = 0;
    goto test;
body:
    if (*(int*)(*(char**)(s0 + 0x74) + i * 16) == 0x1300) return 1;
    i++;
test:
    if (i < n) goto body;
    return 0;
}
extern "C" void* CCharacterProxy_Destruct(char* t, short fl) {
    if (t) {
        *(void**)t = D_008501C0;
        char* s0 = func_00213020(t);
        func_005F4430(s0);
        int n = *(int*)(s0 + 0x78);
        if ((s8)has(s0, n)) {
            char tmp[16];
            func_005F4140(tmp, func_00213020(t), 0x1300);
        }
        if (t + 0x120) *(void**)(t + 0x12C) = D_0084A2C0;
        if (t + 0xE0) *(void**)(t + 0xEC) = D_0084A2C0;
        if (t + 0xD0) func_001FDDE0(t + 0xD0);
        if (t + 0xC0) *(void**)(t + 0xCC) = D_0084A2C0;
        if (t + 0xB0) { if (t + 0xB0) func_00214170(t + 0xB0, 0); }
        CAabbAndCastUnit_Destruct(t, 0);
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CCharacterProxy_Destruct was func_0020F310 (address 0x0020F310); evidence: analysis/naming/names.csv */
