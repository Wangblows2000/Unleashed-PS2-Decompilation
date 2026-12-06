#include "common.h"
extern "C" char D_007FE180[];
extern "C" s32 func_00119AD0(void* p);
extern "C" int sq_throwerror(void* p, const char* s);
extern "C" s32 sq_getinstanceup_Wrapper6(void* p, s32 n);
extern "C" void* func_00224C90(void* p, s32 n);
extern "C" void* func_002E2A80(void* v);
extern "C" void func_0043B1C0(void* a, void* b);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper6(p, 2)) {
        v = func_00224C90(p, 2);
        return true;
    }
    return false;
}
extern "C" int TTalkQTE_SQ_SetBgData(u8* self, void* p) {
    if (func_00119AD0(p) != 2) return sq_throwerror(p, D_007FE180);
    void* v;
    if (!get(p, v, Z())) return sq_throwerror(p, D_007FE180);
    func_0043B1C0(self + 0x1B0, func_002E2A80(v));
    return 0;
}
/* TTalkQTE_SQ_SetBgData was func_0047CFC0 (address 0x0047CFC0); evidence: analysis/naming/names.csv */
