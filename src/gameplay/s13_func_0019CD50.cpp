#include "common.h"
extern "C" char* func_00170A40(void*);
extern "C" void func_001856D0(void*, int);
extern "C" void func_0018B0A0(void*);
extern "C" void func_0018B2F0(void*);
extern "C" void func_001856E0(void*, int);
extern "C" void func_0019CD50(char* self) {
    void* p = func_00170A40(self);
    if (*(u8*)(self + 0x5C)) {
        func_001856D0(func_00170A40(self), 0);
    }
    func_0018B0A0(p);
    func_0018B2F0(p);
    func_001856E0(p, 5);
}
