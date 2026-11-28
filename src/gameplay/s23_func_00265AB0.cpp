#include "common.h"
extern "C" int func_00170A40(int);
extern "C" void func_001856D0(int, int);
extern "C" void func_0018B0A0(int);
extern "C" void func_0018B2F0(int);
extern "C" void func_00265AB0(char* self) {
    int a = func_00170A40((int)self);
    if (*(u8*)(self + 0xE0)) {
        func_001856D0(func_00170A40((int)self), 0);
    }
    func_0018B0A0(a);
    func_0018B2F0(a);
}
