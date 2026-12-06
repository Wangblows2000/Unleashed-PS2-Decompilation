#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_001EF4B0(int);
extern "C" CVector func_001F9C90(int);
extern "C" CVector func_001F9C80(int);
extern "C" CVector func_000DB420(int, CVector);
extern "C" void func_00185730(char* self, int a, int b) {
    int h = func_001EF4B0(*(int*)(self + 0xD0));
    func_000DB420(a, func_001F9C90(h));
    func_000DB420(b, func_001F9C80(h));
}
