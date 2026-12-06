#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, int f);
extern "C" void func_00286560(void* p, int f);
extern "C" u8 D_00850360[];
extern "C" u8 D_0084A130[];
extern "C" void* CSDLIB_CResourceBase_CSDLIB_Scene_Construct(char* self) {
    *(void**)self = D_00850360;
    char* m = self + 4;
    CSDLIB_RCPtrAbs_Construct(m);
    *(void**)m = D_0084A130;
    func_002865A0(m, 0);
    func_00286560(m, 0);
    *(int*)(self + 0xC) = 0;
    return self;
}
/* CSDLIB_CResourceBase_CSDLIB_Scene_Construct was func_00219E20 (address 0x00219E20); evidence: analysis/naming/names.csv */
