#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(int, char*);
extern "C" int func_00229910(char* self, int x, int y, int z) {
    func_000DB420(x, self + 0x20);
    func_000DB420(y, self + 0x30);
    func_000DB420(z, self + 0x40);
    return 1;
}
