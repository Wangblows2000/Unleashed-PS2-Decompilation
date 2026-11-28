#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_00164070();
extern "C" void func_002ABE10(void*);
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" char* D_00872F48;
extern "C" void func_002ABC40(char* a0) {
    func_00164070();
    func_002ABE10(a0);
    C_0084A2C0 loc;
    func_001F94C0(&loc);
    func_000DB420(&loc, D_00872F48 + 0xD0);
    func_000DB420(a0 + 0xB0, &loc);
}
