#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char* func_00164070();
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_001F94D0(void* a, f32 f);
extern "C" void func_001F92E0(void* a, void* b);
extern "C" void func_003866D0(char* t) {
    char* s = func_00164070();
    func_000DB420(t + 0x60, s + 0xA50);
    func_001F94D0(t + 0x60, 5.0f);
    func_001F92E0(t + 0x60, s + 0x520);
}
