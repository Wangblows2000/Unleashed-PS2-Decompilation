#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char* func_00164070();
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_001F94D0(void* a, f32 f);
extern "C" void func_001F92E0(void* a, void* b);
extern "C" void func_003866D0(char* t) {
    char* s = func_00164070();
    func_000DB420(t + 0x60, s + 0xA50);
    func_001F94D0(t + 0x60, 5.0f);
    func_001F92E0(t + 0x60, s + 0x520);
}
