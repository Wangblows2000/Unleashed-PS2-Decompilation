#include "common.h"
extern "C" char D_007F4980[];
extern "C" char D_007F4BA0[];
extern "C" char D_007F4BB0[];
extern "C" char D_007F4BC8[];
extern "C" char D_007F4EA0[];
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
class C_00850390 {
public:
    virtual ~C_00850390() { CSDLIB_RCPtrAbs_Construct2(this, 0); }
    void* p;
};
extern "C" C_00850390 func_002194A0(void*, char*, char*, s32);
extern "C" void func_00217920(void*, char*);
extern "C" s32 func_0047D8A0(void);
extern "C" s32 func_0047DB70(s32);
extern "C" void func_00218A70(void*, char*, char*, s8);
extern "C" void func_003E59A0(u8* self) {
    char* tab[3] = {D_007F4BB0, D_007F4BA0, 0};
    for (s32 i = 0; tab[i] != 0; i++) {
        func_002194A0(self + 0x4B8, tab[i], D_007F4980, 1);
        func_00217920(self + 0x4B8, tab[i]);
        func_00218A70(self + 0x4B8, tab[i], D_007F4BC8, (s8)func_0047DB70(func_0047D8A0()));
        func_00218A70(self + 0x4B8, tab[i], D_007F4EA0, (s8)func_0047DB70(func_0047D8A0()));
    }
}
