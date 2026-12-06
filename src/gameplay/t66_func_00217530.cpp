#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void* l, void* a, void* b);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* l, s32 f);
extern "C" s32 func_00286520(void* l);
extern "C" char* func_002864C0(void* l);
extern "C" s32 func_00217440(void* a, void* b, void* c);
struct L217530 {
    char b[8];
    L217530(void* a, void* c) { CsdmProject_GetSceneByKey(this, a, c); }
    ~L217530() { *(void**)this = D_00850390; CSDLIB_RCPtrAbs_Construct2(this, 0); }
    bool bad() { return !(func_00286520(this) != 0); }
};
static inline bool chk217530(void** self, void* a) {
    bool r;
    if (*self) {
        L217530 l(*self, a);
        r = true;
        if (!l.bad()) {
            if (!*(s32*)(func_002864C0(&l) + 0xB0)) r = false;
        }
        return r;
    }
    return true;
}
extern "C" s32 func_00217530(void** self, void* a, void* b) {
    if (!chk217530(self, a)) return 0;
    return func_00217440(self, a, b);
}
