#include "common.h"
class UnkVirt_0040D920 { public: char pad[0x10]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); };
extern "C" void func_0040D630(void*);
extern "C" int func_000E5920();
extern "C" void func_000E52E0(int);
extern "C" int func_00364F90();
extern "C" int func_00365270(int, int, int);
extern "C" void func_0036B440(int);
extern "C" void func_00365180(int);
extern "C" void func_0036F790(int, int);
extern "C" int func_0040D920(char* self) {
    switch (*(int*)(self + 0x40)) {
    case 0:
        func_0040D630(self);
        func_000E52E0(func_000E5920());
        (*(UnkVirt_0040D920**)(self + 0x3C))->v4();
        *(int*)(self + 0x44) = 1;
        break;
    case 1:
        *(int*)(self + 0x44) = 2;
        break;
    case 2:
        if ((u8)func_00365270(func_00364F90(), 4, 1)) {
            func_0036B440(func_00364F90());
            func_00365180(func_00364F90());
            func_0036F790(func_00364F90(), 0);
            return 2;
        }
        break;
    }
    return 0;
}
