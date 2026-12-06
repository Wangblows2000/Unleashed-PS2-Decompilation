#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, int);
extern "C" char D_0084A140[];
extern "C" char D_0084A130[];
extern "C" char D_00851E50[];
extern "C" char D_0085D4F0[];
extern "C" void* CSDLIB_CTexListPS2_Construct(void** s) {
    void** m = s + 1;
    *s = D_0084A140;
    CSDLIB_RCPtrAbs_Construct(m);
    *m = D_0084A130;
    func_002865A0(m, 0);
    *s = D_00851E50;
    s[3] = 0;
    s[4] = 0;
    *s = D_0085D4F0;
    s[5] = 0;
    s[6] = 0;
    return s;
}
/* CSDLIB_CTexListPS2_Construct was func_004F6390 (address 0x004F6390); evidence: analysis/naming/names.csv */
