// near miss: 24/44, &member kept in $s3 not reproduced; ctor call uses p+4
#include "common.h"
extern "C" u8 D_00851F40[];
extern "C" u8 D_00851F30[];
extern "C" u8 D_0084A130[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" void CsdmRCPtr_Assign(void*, s32);
static inline u8* mk(u8* r) {
    CSDLIB_RCPtrAbs_Construct(r);
    return r;
}
extern "C" u8* CSDLIB_CFontList_Construct(u8* p, s32 a, s32 b) {
    *(void**)p = D_00851F40;
    u8* r = mk(p + 4);
    *(void**)r = D_0084A130;
    func_002865A0(r, 0);
    func_00286560(r, 0);
    *(s32*)(p + 0xC) = 0;
    *(void**)p = D_00851F30;
    func_00286560(r, 0);
    *(s32*)(p + 0xC) = 0;
    CsdmRCPtr_Assign(r, b);
    *(s32*)(p + 0xC) = a;
    return p;
}
/* CSDLIB_CFontList_Construct was func_00283E20 (address 0x00283E20); evidence: analysis/naming/names.csv */
