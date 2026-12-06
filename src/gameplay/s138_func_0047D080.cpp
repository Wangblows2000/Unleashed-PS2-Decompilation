#include "common.h"
extern "C" {
s32 func_00119AD0(void* p);
s32 sq_throwerror(void* p, void* s);
s32 sq_getinstanceup_Wrapper6(void* p, int n);
s32 func_00224C90(void* p, int a);
void* func_002E2A80(s32 r);
void LoadNcpFilesFromArchive(void* p, void* q);
void* func_00222FE0(void* p, void* s);
void func_00216E00(void* p, void* q);
void func_00217220(void* p);
}
extern char D_007FE1B0[]; extern char D_007FE010[];
struct Z {};
static inline bool h(void* a, int n, s32& out, Z) {
    if (sq_getinstanceup_Wrapper6(a, n)) { out = func_00224C90(a, n); return true; }
    return false;
}
extern "C" int TTalkQTE_SQ_SetBaseData(char* self, void* a) {
    if (func_00119AD0(a) != 2) return sq_throwerror(a, D_007FE1B0);
    s32 r;
    if (!h(a, 2, r, Z())) return sq_throwerror(a, D_007FE1B0);
    LoadNcpFilesFromArchive(self + 0x144, func_002E2A80(r));
    func_00216E00(self + 0x1D0, func_00222FE0(self + 0x144, D_007FE010));
    func_00217220(self + 0x1D0);
    func_00216E00(self + 0x1F4, func_00222FE0(self + 0x144, D_007FE010));
    func_00217220(self + 0x1F4);
    func_00216E00(self + 0x5C8, func_00222FE0(self + 0x144, D_007FE010));
    func_00217220(self + 0x5C8);
    return 0;
}
/* TTalkQTE_SQ_SetBaseData was func_0047D080 (address 0x0047D080); evidence: analysis/naming/names.csv */
