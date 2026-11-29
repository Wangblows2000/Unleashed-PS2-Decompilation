#include "common.h"
struct P { s32 a, b; };
extern "C" P D_00872DC0;
extern "C" P D_00872DC8;
extern "C" P D_00872DD0;
extern "C" P D_00872DD8;
extern "C" P D_00872DE0;
extern "C" char D_0087FCD0[];
extern "C" char D_0087FCE0[];
extern "C" char D_0087FCF0[];
extern "C" char D_0087FD00[];
extern "C" char D_0087FD10[];
extern "C" void func_001162C0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083A4B0() {
    D_00872DC0.a = 0x01000001; D_00872DC0.b = 0;
    func_00539F80(&D_00872DC0, func_001162C0, D_0087FCD0);
    D_00872DC8.a = 0x01000008; D_00872DC8.b = 1;
    func_00539F80(&D_00872DC8, func_001162C0, D_0087FCE0);
    D_00872DD0.a = 0x01000008; D_00872DD0.b = 0;
    func_00539F80(&D_00872DD0, func_001162C0, D_0087FCF0);
    D_00872DD8.a = 0x05000002; D_00872DD8.b = 1;
    func_00539F80(&D_00872DD8, func_001162C0, D_0087FD00);
    D_00872DE0.a = 0x05000002; D_00872DE0.b = -1;
    func_00539F80(&D_00872DE0, func_001162C0, D_0087FD10);
}
