#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_00164070();
extern "C" CVector func_00183250(int);
extern "C" int func_00164090(char*);
extern "C" void func_00161D50(char*, int);
extern "C" void func_002078F0(char* self) {
    CVector t = func_00183250(func_00164070());
    func_00161D50(self + 0xC4, func_00164090(self));
}
