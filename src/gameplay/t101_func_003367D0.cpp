#include "common.h"
struct Obj { char pad[0x4C]; u8 f0 : 1; u8 f1 : 1; char pad2[0x1F]; s32 f6C; char pad3[0x168]; char f1D8[4]; };
struct L { void* vp; int pad; };
extern "C" char D_00850390[];
extern "C" char D_007D5248[];
extern "C" char D_007D5258[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" char D_007D52E8[];
extern "C" char D_007D52F0[];
extern "C" void* D_00872F48;
extern "C" void* D_00872CE8;
extern "C" s32 func_00217530(void*, const char*, const char*);
extern "C" void func_002194A0(void*, void*, const char*, const char*, s32);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" void func_002C5C30(u32, s32, s32, s32);
extern "C" void func_000EFA20(void*, s32);
extern "C" void* func_001ED970(void*);
extern "C" void func_003A8D90(void*);
extern "C" void func_003367D0(Obj* self) {
    const char* names[3] = { D_007D5248, D_007D5258, 0 };
    s32 i;
    for (i = 0; names[i]; i++) {
        if (func_00217530(self->f1D8, names[i], D_007D4FB0)) {
            if (i == self->f6C) {
                L t;
                func_002194A0(&t, self->f1D8, names[i], D_007D52E8, 1);
                t.vp = D_00850390;
                CSDLIB_RCPtrAbs_Construct2(&t, 0);
                func_002C5C30(0xF03A9, 0x10, 1, 0);
            } else {
                L t;
                func_002194A0(&t, self->f1D8, names[i], D_007D4FB8, 1);
                t.vp = D_00850390;
                CSDLIB_RCPtrAbs_Construct2(&t, 0);
            }
        }
    }
    for (i = 0; names[i]; i++) {
        if (func_00217530(self->f1D8, names[i], D_007D52F0)) {
            if (i == 0) func_000EFA20(D_00872CE8, 3);
            else func_000EFA20(D_00872CE8, 1);
            self->f0 = 1;
            func_003A8D90(func_001ED970(D_00872F48));
            return;
        }
    }
}
