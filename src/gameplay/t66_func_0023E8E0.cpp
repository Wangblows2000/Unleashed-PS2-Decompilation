#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_getinstanceup_Wrapper5(void* L, s32 i);
extern "C" void* sq_getinstanceup_Wrapper4(void* L, s32 i);
extern "C" s32 func_0023B9F0(void* self, void* p, s32 k);
extern "C" void func_00116D20(void* L, u8 b);
struct Z23E8E0 {};
static inline bool get23E8E0(void* L, s32 i, void** out, Z23E8E0) {
    if (sq_getinstanceup_Wrapper5(L, i)) {
        *out = sq_getinstanceup_Wrapper4(L, i);
        return true;
    }
    return false;
}
extern "C" s32 func_0023E8E0(void* self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        void* p;
        if (get23E8E0(L, 2, &p, Z23E8E0())) {
            func_00116D20(L, func_0023B9F0(self, p, 0xB));
            return 1;
        }
    } else if (n == 1) {
        func_00116D20(L, func_0023B9F0(self, 0, 0xB));
        return 1;
    }
    return -1;
}
