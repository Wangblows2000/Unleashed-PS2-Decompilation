#include "common.h"
extern "C" char D_00851EF0[], D_00851EA0[], D_00851EB0[], D_0084A130[];
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct Sv { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void*); };
extern "C" Sv* func_0028DEE0();
extern "C" void* CSDLIB_CResourceBase_CSDLIB_MotionPattern_Construct(char* p, s16 n) {
    if (p) {
        *(void**)p = D_00851EF0;
        if (p + 0x18) { *(void**)(p + 0x18) = D_00851EA0; CSDLIB_RCPtrAbs_Construct2(p + 0x18, 0); }
        if (p) {
            *(void**)p = D_00851EB0;
            *(int*)(p + 0xC) = 0;
            if (p + 4) { *(void**)(p + 4) = D_0084A130; CSDLIB_RCPtrAbs_Construct2(p + 4, 0); }
        }
        if (n > 0) func_0028DEE0()->v4(p);
    }
    return p;
}
/* CSDLIB_CResourceBase_CSDLIB_MotionPattern_Construct was func_00281EC0 (address 0x00281EC0); evidence: analysis/naming/names.csv */
