#include "common.h"
extern "C" void func_001142C0(void* p);
extern "C" s32 func_00522DE0();
extern "C" void func_001133C0();
extern "C" void func_00522DD0(void* v);
extern "C" void func_000D9530(void* p);
extern "C" void func_00113A20(void* t, s32 a, s32 b);
extern "C" void func_00527EB0(s32 a);
extern u8 D_00872DB8;
extern "C" void func_00113900(char* t) {
    if (*(s32*)(t + 0x194)) {
        if (*(u8*)(t + 0x28)) {
            if (*(u8*)(t + 0x2E) == 1) {
                if ((*(s32*)(t + 0x40) >= 0) == 1) {
                    func_001142C0(&D_00872DB8);
                    D_00872DB8 = 1;
                    s32 s = func_00522DE0();
                    func_00522DD0((void*)func_001133C0);
                    func_000D9530(t + 0xF8);
                    func_00113A20(t, 0x307, 0);
                    func_00527EB0(1);
                    func_00522DD0((void*)s);
                }
            }
        }
    }
}
