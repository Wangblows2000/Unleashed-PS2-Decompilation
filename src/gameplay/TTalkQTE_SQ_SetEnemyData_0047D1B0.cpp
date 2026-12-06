#include "common.h"
extern "C" {
s32 func_00119AD0(void* p);
s32 sq_throwerror(void* p, void* s);
s32 sq_getinstanceup_Wrapper6(void* p, int n);
s32 func_00224C90(void* p, int a);
s32 func_002E2A80(s32 a);
void func_00406B20(void* p, s32 a);
void func_00407040(void* p, s32 a);
s32 func_00407270(void* p, s32 a);
}
extern char D_007FE1E0[];
extern "C" s32 D_00766530[];
struct Z {};
static inline bool h(void* a, int n, s32& out, Z) {
    if (sq_getinstanceup_Wrapper6(a, n)) { out = func_00224C90(a, n); return true; }
    return false;
}
extern "C" int TTalkQTE_SQ_SetEnemyData(char* self, void* a) {
    if (func_00119AD0(a) != 3) return sq_throwerror(a, D_007FE1E0);
    s32 r1;
    if (!h(a, 2, r1, Z())) return sq_throwerror(a, D_007FE1E0);
    s32 r2;
    if (!h(a, 3, r2, Z())) return sq_throwerror(a, D_007FE1E0);
    s32 x = func_002E2A80(r2);
    s32 y = func_002E2A80(r1);
    func_00406B20(self + 0x220, y);
    func_00407040(self + 0x400, x);
    for (int i = 0; i < 3; i++) {
        *(s32*)(self + 0x434 + i * 4) = func_00407270(self + 0x400, D_00766530[i]);
    }
    return 0;
}
/* TTalkQTE_SQ_SetEnemyData was func_0047D1B0 (address 0x0047D1B0); evidence: analysis/naming/names.csv */
