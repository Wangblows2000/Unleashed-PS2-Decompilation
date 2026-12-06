#include "common.h"
extern "C" void func_001F9760(void* d, void* s);
extern "C" void* func_00164070(void* a);
extern "C" void func_0032A710(void* t);
extern "C" void func_0032A9D0(void* t);
extern "C" void func_0032B1D0(void* t);
extern "C" f32 func_000F6AF0(void* t);
extern "C" void func_0027F460(void* o, void* a, void* b, void* c, f32 f);
extern "C" void func_00303660(void* o, void* a, void* b, void* c, f32 f);
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(void* s) { func_001F9760(this, s); } };
extern "C" void func_0032A570(char* t) {
    void* o = func_00164070(t);
    switch (*(int*)(t + 0x88)) {
    case 0: func_0032A710(t); break;
    case 1: func_0032A9D0(t); break;
    case 2: func_0032B1D0(t); break;
    }
    {
        CVector a(t + 0x90);
        CVector b(t + 0xA0);
        CVector c(t + 0xB0);
        func_0027F460(o, &a, &b, &c, func_000F6AF0(t));
    }
    CVector d(t + 0x90);
    CVector e(t + 0xA0);
    CVector f(t + 0xB0);
    func_00303660(o, &d, &e, &f, func_000F6AF0(t));
}
