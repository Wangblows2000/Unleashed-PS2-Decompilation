#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" void func_0018B8D0(void*, int, CVector*, CVector*);
extern "C" void func_0018B860(void* self) {
    CVector a;
    CVector b;
    func_0018B8D0(self, 0, &a, &b);
}
