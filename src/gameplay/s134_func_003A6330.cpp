#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" char D_007EFF08[];
extern "C" char D_007EFF18[];
extern "C" char D_007F04A8[];
extern "C" char D_007F0678[];
extern "C" char D_007F0688[];
extern "C" char D_007EFED0[];
extern u32 D_00872F48;
extern "C" int func_0010D330(void* a);
extern "C" int func_00217530(void* a, void* b, void* c);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" int func_001ED7D0(u32 a, int b, int c);
extern "C" void func_003A5CA0(void* s);
extern "C" void CsdDisp_UpdateGameOver(void* s);
extern "C" void func_003A61A0(void* s);
extern "C" void func_003A6330(u8* self) {
    if (*(void**)(self + 0x86C)) {
        if (self[0xA47]) {
            if (func_0010D330(D_0087F7B0)) {
                if (func_00217530(self + 0x854, D_007EFF08, D_007EFF18)) func_003A5CA0(self);
            } else {
                if (func_00217530(*(void**)(self + 0x86C), D_007EFF08, D_007EFF18)) func_003A5CA0(self);
            }
        }
        if (func_00217440(*(void**)(self + 0x86C), D_007EFF08, D_007F04A8)) {
            if (!self[0xA45]) {
                if (!func_001ED7D0(D_00872F48, 0, 0)) {
                    if (func_00217530(*(void**)(self + 0x86C), D_007F0678, D_007EFED0)) CsdDisp_UpdateGameOver(self);
                } else {
                    if (func_00217530(*(void**)(self + 0x86C), D_007F0688, D_007EFED0)) CsdDisp_UpdateGameOver(self);
                }
            }
        }
        if (self[0xA48]) {
            if (func_0010D330(D_0087F7B0)) {
                if (func_00217530(self + 0x854, D_007EFF08, D_007EFF18)) func_003A61A0(self);
            } else {
                if (func_00217530(*(void**)(self + 0x86C), D_007EFF08, D_007EFF18)) func_003A61A0(self);
            }
        }
    }
}
