#include "common.h"
extern "C" void func_002F1A10(void* p, short f);
extern "C" void func_002A34F0(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_00853C40[];
extern "C" u8 D_00853C70[];
extern "C" u8 D_0084A2C0[];
extern "C" int D_008732C0;
static inline void chain(char* t) {
    if (t + 0x1D0) {
        if (t + 0x220) { if (t + 0x220) *(void**)(t + 0x22C) = D_0084A2C0; }
        if (t + 0x1D0) {
            if (t + 0x1F0) *(void**)(t + 0x1FC) = D_0084A2C0;
        }
    }
}
extern "C" void* CObjNutsBattle_Destruct(char* t, short fl) {
    if (t) {
        *(void**)(t + 0x1C) = D_00853C40;
        D_008732C0 = 0;
        char* m = t + 0x20;
        if (m) {
            *(void**)(t + 0x28) = D_00853C70;
            func_002F1A10(m, fl);
            chain(t);
            func_002A34F0(t + 0x20, 0);
        }
        TObject_Destruct(t, 0);
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CObjNutsBattle_Destruct was func_002F3090 (address 0x002F3090); evidence: analysis/naming/names.csv */
