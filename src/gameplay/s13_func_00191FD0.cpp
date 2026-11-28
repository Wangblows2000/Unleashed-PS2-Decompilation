#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_007C2DD0[];
extern "C" void func_00178820(int, int);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_00191FD0(char* self) {
    func_00178820(*(int*)(self + 0x37C), 0x49);
    func_000DB420(self + 0x450, D_007C2DD0);
    *(int*)(self + 0x460) = 0;
    func_000DB420(self + 0x440, D_007C2DD0);
}
