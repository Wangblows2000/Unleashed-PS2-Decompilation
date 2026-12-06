#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char* func_00164070();
extern "C" void func_0037F060(void*, int, f32, int, int);
extern "C" void func_0037ED30(void*);
extern "C" void func_0037EF00(void*, int);
extern "C" CVector func_000DB420(void*, const CVector&);
extern "C" CVector D_007C2DD0;
extern "C" void func_00383E60(char* t) {
    char* s = func_00164070();
    *(int*)(t + 0x64) = 0;
    *(int*)(t + 0x90) = 0;
    *(int*)(t + 0x5C) = 0;
    *(f32*)(t + 0x94) = 1.5f;
    int m = *(int*)(s + 0x9EC);
    if (m == 0) {
        *(int*)(s + 0xA14) = 0;
        *(int*)(s + 0xA28) = 1;
        func_0037F060(s, 0, 1.0f, 0, 0);
        *(int*)(t + 0x5C) = 0;
    } else if (m == 1) {
        func_0037F060(s, 7, 1.0f, 1, 0);
        *(int*)(t + 0x5C) = 100;
    } else if (m == 2) {
        func_0037F060(s, 7, 1.0f, 1, 0);
        *(int*)(t + 0x5C) = 500;
    }
    func_0037ED30(s);
    func_0037EF00(s, 0);
    func_000DB420(s + 0xA80, D_007C2DD0);
}
