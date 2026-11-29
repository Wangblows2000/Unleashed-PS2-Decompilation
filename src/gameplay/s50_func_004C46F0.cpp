#include "common.h"
extern "C" void func_002F39D0(void* p);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_002AFBD0(void* a, s32 b);
extern "C" u8 D_0087C600[];
extern "C" u8 D_002AF400[];
extern "C" u8 D_00898570[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_004C46F0(u8* self) {
    func_002F39D0(self + 0x26C);
    if (*(s32*)(self + 0x268) != -1) {
        if (D_00873234 == 0) {
            if (D_00872CEC == 0) {
                func_002AF3C0(D_0087C600);
                func_00539F80(D_0087C600, D_002AF400, D_00898570);
                D_00872CEC = 1;
            }
            D_00873234 = D_0087C600;
        }
        func_002AFBD0(D_00873234, *(s32*)(self + 0x268));
        *(s32*)(self + 0x268) = -1;
    }
}
