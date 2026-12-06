#include "common.h"
class UnkVirt_000D2260 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void* v3(s32, const char*, s32); };
extern "C" UnkVirt_000D2260* func_0028DEE0();
extern "C" char D_007A6350[];
extern "C" u8 D_0084A140[];
extern "C" u8 D_0084A130[];
extern "C" u8 D_00851E50[];
extern "C" u8 D_0084A0F0[];
extern "C" u8 D_0084A120[];
extern "C" const s32 D_00815CA0[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, void*);
extern "C" void func_000D2260(u8* self) {
    u8* p = (u8*)func_0028DEE0()->v3(0x18, D_007A6350, 0x28);
    if (p) {
        *(void**)p = D_0084A140;
        u8* m = p + 4;
        CSDLIB_RCPtrAbs_Construct(m);
        *(void**)m = D_0084A130;
        func_002865A0(m, 0);
        *(void**)p = D_00851E50;
        *(s32*)(p + 0xC) = 0;
        *(s32*)(p + 0x10) = 0;
        *(void**)p = D_0084A0F0;
        *(s32*)(p + 0x14) = D_00815CA0[0];
    }
    CSDLIB_RCPtrAbs_Construct(self);
    *(void**)self = D_0084A120;
    func_00286560(self, p);
}
