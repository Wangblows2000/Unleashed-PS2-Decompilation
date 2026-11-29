#include "common.h"
extern const u8 D_008721E8 __attribute__((section(".sdata")));
extern "C" char D_007FB8A0[];
extern "C" char D_007FBA48[];
extern "C" char D_007FBA50[];
extern "C" char D_007FBA60[];
extern "C" char D_007FBA38[];
extern "C" char D_007FBA70[];
extern "C" char D_007FBA80[];
extern "C" char D_007FBA88[];
extern "C" char D_007FBA90[];
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DB70(void*);
extern "C" void func_00218A70(void*, const char*, const char*, s32);
extern "C" void func_00218D20(void*, const char*, const char*, const char*);
struct O_00455FB0 { char p0[0x124]; char m124[0x18]; char m13C[4]; };
extern "C" void func_00455FB0(O_00455FB0* s) {
    if (D_008721E8) {
        s8 c = func_0047DB70(func_0047D8A0());
        func_00218A70(s->m124, D_007FB8A0, D_007FBA48, c);
        func_00218A70(s->m124, D_007FB8A0, D_007FBA50, c);
        func_00218A70(s->m124, D_007FB8A0, D_007FBA60, c);
    } else {
        switch (func_0047DB70(func_0047D8A0())) {
        case 0:
            func_00218D20(s->m13C, D_007FBA38, D_007FBA70, D_007FBA80);
            break;
        case 1:
            func_00218D20(s->m13C, D_007FBA38, D_007FBA70, D_007FBA88);
            break;
        case 2:
            func_00218D20(s->m13C, D_007FBA38, D_007FBA70, D_007FBA90);
            break;
        }
    }
}
