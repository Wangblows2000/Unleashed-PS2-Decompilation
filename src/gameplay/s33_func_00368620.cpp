#include "common.h"
extern "C" void func_00368740(void* self);
extern "C" s32 func_0036D350(void* self);
extern "C" void func_0036C240(void* self, s32 a, s32 b);
extern "C" void func_003686A0(void* self, s32 a);
extern "C" void func_00368620(void* self, s32 k) {
    func_00368740(self);
    switch (k) {
    case 6:
        if (func_0036D350(self) != 1) {
            func_0036C240(self, 8, 0);
        }
        break;
    default:
        break;
    }
    func_003686A0(self, 0xF);
}
