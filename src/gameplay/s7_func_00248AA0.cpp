#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(char*, int);
extern "C" void func_001F9440(char*);
extern "C" void func_00248AA0(char* self, int a, int b) {
    func_000DB420(self + 0x470, a);
    if (b) func_001F9440(self + 0x470);
    *(u8*)(self + 0x388) = 1;
}
