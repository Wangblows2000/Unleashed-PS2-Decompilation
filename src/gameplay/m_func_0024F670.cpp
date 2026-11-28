#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_001EF220();
extern "C" C_0084A2C0 func_000DB420(int, int);
extern "C" int func_0024F670(int, char* p) {
    func_000DB420(*(int*)(p + 0x10), func_001EF220());
    return 1;
}
