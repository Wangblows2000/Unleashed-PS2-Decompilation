#include "common.h"
extern "C" u8 D_0084A120[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" void* func_00216C70(char* p) {
    char* s = p + 4;
    CSDLIB_RCPtrAbs_Construct(s);
    *(void**)s = D_0084A120;
    func_002865A0(s, 0);
    s32* q = (s32*)(p + 0xC);
    for (u32 i = 0; i < 3; i++) q[i] = 0;
    *(s32*)p = 0;
    func_00286560(p + 4, 0);
    return p;
}
