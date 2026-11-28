#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_00164070();
extern "C" C_0084A2C0 func_00183250(int);
extern "C" int func_00164090(char*);
extern "C" void func_00161D50(char*, int);
extern "C" void func_002078F0(char* self) {
    C_0084A2C0 t = func_00183250(func_00164070());
    func_00161D50(self + 0xC4, func_00164090(self));
}
