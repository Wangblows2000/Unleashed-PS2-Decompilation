#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_00164070();
extern "C" void func_001E3FA0(void* a);
extern "C" void func_0018D3E0(void* a, int b);
extern "C" CVector func_00187210(void* a);
extern "C" void func_001859B0(void* a, const CVector& b);
extern "C" void func_00188DC0(void* a, void* b);
extern "C" void func_002D62C0(void* a, int b);
extern "C" void* D_008731C4;
extern "C" void func_003C4220(char* self) {
    void* s = func_00164070();
    func_001E3FA0(s);
    func_0018D3E0(s, 0);
    *(int*)(self + 0x68) = 0;
    *(u8*)(self + 0x6C) = 0;
    *(u8*)(self + 0x6D) = 1;
    func_001859B0(s, func_00187210(s));
    func_00188DC0(s, D_008731C4);
    func_002D62C0((char*)s + 0x3FC, 0x10);
}
