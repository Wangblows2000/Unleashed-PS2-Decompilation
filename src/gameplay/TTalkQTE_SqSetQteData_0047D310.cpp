#include "common.h"
extern "C" char D_007FE210[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_throwerror(void* L, char* m);
extern "C" s32 sq_getinstanceup_Wrapper6(void* L, s32 n);
extern "C" void* func_00224C90(void* L, s32 i);
extern "C" void* func_002E2A80(void* o);
extern "C" char D_007FDEE0[];
extern "C" void LoadNcpFilesFromArchive(void* a, void* b);
extern "C" void* func_00222FE0(void* a, char* b);
extern "C" void func_00216E00(void* a, void* b);
extern "C" void func_00217220(void* a);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper6(p, 2)) {
        v = func_00224C90(p, 2);
        return true;
    }
    return false;
}
extern "C" s32 TTalkQTE_SqSetQteData(char* self, void* L) {
    if (func_00119AD0(L) != 2) return sq_throwerror(L, D_007FE210);
    void* o;
    if (!get(L, o, Z())) return sq_throwerror(L, D_007FE210);
    LoadNcpFilesFromArchive(self + 0x514, func_002E2A80(o));
    func_00216E00(self + 0x524, func_00222FE0(self + 0x514, D_007FDEE0));
    func_00217220(self + 0x524);
    return 0;
}
/* TTalkQTE_SqSetQteData was func_0047D310 (address 0x0047D310); evidence: analysis/naming/names.csv */
