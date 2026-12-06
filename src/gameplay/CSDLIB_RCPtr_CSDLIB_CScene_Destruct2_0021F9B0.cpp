#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 CSDLIB_RCPtr_CSDLIB_CScene_Destruct2(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            if (t) {
                *(void**)t = D_00850390;
                CSDLIB_RCPtrAbs_Construct2(t, 0);
            }
            func_000D6BF0(t);
        }
    }
    return 0;
}
/* CSDLIB_RCPtr_CSDLIB_CScene_Destruct2 was func_0021F9B0 (address 0x0021F9B0); evidence: analysis/naming/names.csv */
