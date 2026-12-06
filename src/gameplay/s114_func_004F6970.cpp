#include "common.h"
class UnkVirt_004F6970 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual char* v3(int, void*, int); };
extern "C" UnkVirt_004F6970* func_0028DEE0();
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, int);
extern "C" void func_00286560(void*, void*);
extern u8 D_007A6350[];
extern u8 D_0084A120[];
extern u8 D_0084A130[];
extern u8 D_0084A140[];
extern u8 D_00851E50[];
extern u8 D_0085D4F0[];
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_CreateTexListPS2(char* self) {
    char* p = func_0028DEE0()->v3(0x1C, D_007A6350, 0x28);
    if (p) {
        char* m = p + 4;
        *(void**)p = D_0084A140;
        CSDLIB_RCPtrAbs_Construct(m);
        *(void**)m = D_0084A130;
        func_002865A0(m, 0);
        *(void**)p = D_00851E50;
        *(int*)(p + 0xC) = 0;
        *(int*)(p + 0x10) = 0;
        *(void**)p = D_0085D4F0;
        *(int*)(p + 0x14) = 0;
        *(int*)(p + 0x18) = 0;
    }
    CSDLIB_RCPtrAbs_Construct(self);
    *(void**)self = D_0084A120;
    func_00286560(self, p);
}
/* CSDLIB_RCPtr_CSDLIB_CTexList_CreateTexListPS2 was func_004F6970 (address 0x004F6970); evidence: analysis/naming/names.csv */
