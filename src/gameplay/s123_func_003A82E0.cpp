#include "common.h"
extern "C" f32 D_00873464;
extern "C" s32 D_0087F7B0[];
extern "C" u8 D_00871C28;
extern "C" char* D_00872F48;
extern "C" int func_00324B20(int a);
extern "C" void func_00218440(void* a, f32 f);
extern "C" void* func_0042D1F0();
extern "C" int func_0042D970(void* a);
extern "C" void func_003A80D0(void* a, f32 f);
extern "C" void func_003A7EB0(void* a, f32 f);
extern "C" int func_0010D330(void* a);
extern "C" void func_003A82E0(char* self, f32 dt) {
    if (!func_00324B20(2)) {
        if (*(char**)(self + 0x86C)) {
            if (!func_00324B20(2)) {
                if (D_0087F7B0[0] == 0x58 || D_0087F7B0[0] == 0x2E) {
                    func_00218440(*(char**)(self + 0x87C), dt);
                }
            }
            func_00218440(*(char**)(self + 0x86C), dt);
            if (func_0042D970(func_0042D1F0())) {
                func_003A80D0(self, D_00873464);
            } else {
                func_003A80D0(self, 1.0f);
            }
        }
        if (func_0010D330(D_0087F7B0)) {
            func_00218440(self + 0x854, dt);
        }
        if (*(char**)(self + 0x870)) {
            func_00218440(*(char**)(self + 0x870), dt);
        }
    }
    if (func_00324B20(2) || *(s32*)(D_00872F48 + 0x34) != 0 || *(u8*)(self + 0xA42) != 0) {
        func_003A7EB0(self, D_00873464);
    } else {
        func_003A7EB0(self, 1.0f);
    }
    if (*(char**)(self + 0x874)) {
        func_00218440(*(char**)(self + 0x874), dt);
    }
    if (!func_00324B20(2) || D_00871C28) {
        func_00218440(self + 0x7C4, dt);
    }
}
