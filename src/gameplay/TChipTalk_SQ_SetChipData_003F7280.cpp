#include "common.h"
extern "C" char D_007F5AF0[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_throwerror(void* L, char* m);
extern "C" s32 sq_getinstanceup_Wrapper6(void* L, s32 n);
extern "C" void* func_00224C90(void* L, s32 i);
extern "C" void* func_002E2A80(void* o);
extern "C" char D_007F5810[];
extern "C" void func_004D60B0(void* a, void* x, void* y, void* z);
extern "C" void BasicString_AssignCStr(void* a, char* b);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper6(p, 2)) {
        v = func_00224C90(p, 2);
        return true;
    }
    return false;
}
extern "C" s32 TChipTalk_SQ_SetChipData(char* self, void* L) {
    if (func_00119AD0(L) != 2) return sq_throwerror(L, D_007F5AF0);
    void* o;
    if (!get(L, o, Z())) return sq_throwerror(L, D_007F5AF0);
    void* v = func_002E2A80(o);
    func_004D60B0(*(void**)(self + 0x88), v, v, v);
    BasicString_AssignCStr(self + 0xCC, D_007F5810);
    *(f32*)(*(char**)(self + 0x88) + 0x4BC) = 0.5f;
    return 0;
}
/* TChipTalk_SQ_SetChipData was func_003F7280 (address 0x003F7280); evidence: analysis/naming/names.csv */
