#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_00188FA0(char*);
extern "C" C_0084A2C0 func_000DB420(char*, const C_0084A2C0&);
extern "C" void func_00189070(char*, char*);
extern "C" char D_007C2DD0[];
extern "C" void func_004A04D0(char* self) {
    if (!*(u8*)(self + 0x12C8)) {
        func_000DB420(self + 0x1440, func_00188FA0(self));
        func_00189070(self, D_007C2DD0);
        *(u8*)(self + 0x12C8) = 1;
    }
}
