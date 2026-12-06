#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void func_001FA490(char*, char*);
extern "C" CVector func_001F9D00(char*);
extern "C" int func_002C5D30(int, CVector*, int, int, f32);
extern "C" int func_00490520(char* self, int a1) {
    char t[0x40];
    if (a1 == -1) return -1;
    func_001FA490(t, *(char**)(*(char**)(self + 0x10)) + 0x1E0);
    CVector u = func_001F9D00(t);
    return func_002C5D30(a1, &u, 0, 0, 0.0f);
}