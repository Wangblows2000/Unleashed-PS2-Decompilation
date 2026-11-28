#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" void func_0018B8D0(void*, int, C_0084A2C0*, C_0084A2C0*);
extern "C" void func_0018B860(void* self) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    func_0018B8D0(self, 0, &a, &b);
}
