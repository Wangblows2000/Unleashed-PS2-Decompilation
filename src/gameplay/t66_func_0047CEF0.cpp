#include "common.h"
extern "C" char D_007FE150[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_throwerror(void* L, const char* s);
extern "C" s32 sq_getinstanceup_Wrapper6(void* L, s32 i);
extern "C" void* func_00224C90(void* L, s32 i);
extern "C" void* func_002E2A80(void* p);
extern "C" void func_00345A40(void* a, void* b);
extern "C" void func_003432D0(void* a);
struct Z47CEF0 {};
static inline bool get47CEF0(void* L, s32 i, void** out, Z47CEF0) {
    if (sq_getinstanceup_Wrapper6(L, i)) {
        *out = func_00224C90(L, i);
        return true;
    }
    return false;
}
struct O47CEF0 { char pad[0x198]; void* p198; };
extern "C" s32 TTalkQTE_SQ_SetTextData(O47CEF0* self, void* L) {
    if (func_00119AD0(L) != 2) {
        return sq_throwerror(L, D_007FE150);
    }
    void* p;
    if (!get47CEF0(L, 2, &p, Z47CEF0())) {
        return sq_throwerror(L, D_007FE150);
    }
    func_00345A40(self->p198, func_002E2A80(p));
    func_003432D0(self->p198);
    return 0;
}
/* TTalkQTE_SQ_SetTextData was func_0047CEF0 (address 0x0047CEF0); evidence: analysis/naming/names.csv */
