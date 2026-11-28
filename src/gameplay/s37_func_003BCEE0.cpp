#include "common.h"
extern "C" void* func_00170A40(void* a);
extern "C" void func_001856D0(void* a, int b);
extern "C" void func_0018B0A0(void* a);
extern "C" void func_0018B2F0(void* a);
extern "C" void func_003BCEE0(char* self) {
    void* s = func_00170A40(self);
    if (*(u8*)(self + 0xE0)) {
        func_001856D0(func_00170A40(self), 0);
    }
    func_0018B0A0(s);
    func_0018B2F0(s);
}
