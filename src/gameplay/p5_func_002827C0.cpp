#include "common.h"
extern "C" f32 func_0028BF40(s32 a, s32 b);
extern "C" void func_00281850(s32 h, f32 v);
extern "C" void func_002827D0(char* s, s32 a, s32 b, f32 t);
extern "C" void func_002827C0(char* s, s32 a) {
    func_002827D0(s, a, a, 0.0f);
}
extern "C" void func_002827D0(char* s, s32 a, s32 b, f32 t) {
    func_00281850(*(s32*)(s + 0x34), func_0028BF40(a, b));
}
