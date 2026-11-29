#include "common.h"
extern "C" void func_00475A00(void* self);
extern "C" void func_004755F0(void* self, s32 idx, void* out);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_002AF400();
extern "C" s32 func_002AF780(void* p, s32 a, void* b, s32 c, s32 d);
extern "C" char D_0087C600[];
extern "C" char D_00897F60[];
extern "C" char D_00872CEC;
extern "C" char* D_00873234;
extern "C" s32 D_007FD970[];
extern "C" void func_00475500(char* self, s32 idx, s32 flag) {
    char buf[0x40];
    func_00475A00(self);
    func_004755F0(self, idx, buf);
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00897F60);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    int j = idx << 2; s32* slot = (s32*)(j + (int)self + 0x604);
    *slot = func_002AF780(D_00873234, D_007FD970[idx * 2], buf, 0, flag);
    if ((u8)flag == 1) {
        *slot = -1;
    }
}
