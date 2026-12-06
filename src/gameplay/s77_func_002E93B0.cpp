#include "common.h"
extern "C" void func_002E9F50(void* r, void* a, void* x, void* y);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_0084A2C0[];
struct Loc { int p; int y; int x; int r; };
static inline void mm(char* t, char* a) {
    if (a) {
        if (a) {
            if (a) {
                Loc l;
                l.y = (int)(t + 0x30);
                l.x = *(int*)(t + 0x34);
                func_002E9F50(&l.r, a, &l.x, &l.y);
            }
        }
    }
}
extern "C" void* CVector_Destruct53(char* t, short fl) {
    if (t) {
        mm(t, t + 0x2C);
        char* v = t + 0x10;
        if (v) *(void**)(t + 0x1C) = D_0084A2C0;
        if (t) *(void**)(t + 0xC) = D_0084A2C0;
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CVector_Destruct53 was func_002E93B0 (address 0x002E93B0); evidence: analysis/naming/names.csv */
