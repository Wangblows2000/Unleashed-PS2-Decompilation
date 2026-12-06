#include "common.h"
extern "C" char D_007F5A60[];
extern "C" char D_007F58A0[];
extern "C" char D_007F58A8[];
extern "C" char D_007F58B0[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_throwerror(void* L, const char* s);
extern "C" s32 sq_getinstanceup_Wrapper6(void* L, s32 i);
extern "C" void* func_00224C90(void* L, s32 i);
extern "C" void* func_002E2A80(void* p);
extern "C" s32 func_000FE040(void* a, const char* b);
extern "C" void func_00345A40(void* a, void* b);
extern "C" void func_003432D0(void* a);
struct Z3F6FC0 {};
static inline bool get3F6FC0(void* L, s32 i, void** out, Z3F6FC0) {
    if (sq_getinstanceup_Wrapper6(L, i)) {
        *out = func_00224C90(L, i);
        return true;
    }
    return false;
}
struct O3F6FC0 { char pad[0x6C]; void* p6C; };
extern "C" s32 TChipTalk_SQ_SetTextData(O3F6FC0* self, void* L) {
    if (func_00119AD0(L) != 2) {
        return sq_throwerror(L, D_007F5A60);
    }
    void* p;
    if (!get3F6FC0(L, 2, &p, Z3F6FC0())) {
        return sq_throwerror(L, D_007F5A60);
    }
    void* t = func_002E2A80(p);
    if (func_000FE040(t, D_007F58A0) >= 0 && func_000FE040(t, D_007F58A8) >= 0 && func_000FE040(t, D_007F58B0) >= 0) {
        func_00345A40(self->p6C, t);
        func_003432D0(self->p6C);
    }
    return 0;
}
/* TChipTalk_SQ_SetTextData was func_003F6FC0 (address 0x003F6FC0); evidence: analysis/naming/names.csv */
