#include "common.h"
extern "C" u8 D_0084A140[];
extern "C" u8 D_0084A130[];
extern "C" u8 D_00851E50[];
extern "C" u8 D_0084A0F0[];
extern "C" const int D_00815CA0[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, int);
class UnkCtor_000D1840 { public: UnkCtor_000D1840(); };
UnkCtor_000D1840::UnkCtor_000D1840() {
    char* p = (char*)this;
    *(void**)p = D_0084A140;
    char* m = p + 4;
    CSDLIB_RCPtrAbs_Construct(m);
    *(void**)m = D_0084A130;
    func_002865A0(m, 0);
    *(void**)p = D_00851E50;
    *(int*)(p + 0xC) = 0;
    *(int*)(p + 0x10) = 0;
    *(void**)p = D_0084A0F0;
    *(int*)(p + 0x14) = D_00815CA0[0];
}
/* CTexListTextureArchive_Construct was func_000D1840 (address 0x000D1840); evidence: analysis/naming/names.csv */
