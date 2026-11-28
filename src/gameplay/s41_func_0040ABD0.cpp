#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Sm { int a, b; };
extern "C" Sm D_0087F7B0[];
extern "C" int func_0010D330(void* p);
extern "C" int func_001F8160(int p);
extern "C" C_0084A2C0 func_001F9D00(void* src);
extern "C" void func_004E6290(const C_0084A2C0& p);
extern "C" void func_004E6300();
extern "C" void func_0040ABD0(u8* self) {
    if (func_0010D330(D_0087F7B0)) {
        int v = func_001F8160(*(int*)(self + 0x1A8));
        if (self[0x212] != v) {
            self[0x212] = v;
            if (self[0x212]) {
                func_004E6290(func_001F9D00(self + 0xC0));
            } else {
                func_004E6300();
            }
        }
    }
}
