#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" char D_0087F7B0[];
extern "C" int func_0010D330(void*);
extern "C" int func_001F8160(int);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_004E6290(void*);
extern "C" void func_004E6300();
extern "C" void func_00428D50(char* t) {
    if (func_0010D330(D_0087F7B0)) {
        int v = func_001F8160(*(int*)(t + 0x1BC));
        if (*(unsigned char*)(t + 0x280) != v) {
            *(unsigned char*)(t + 0x280) = v;
            if (*(unsigned char*)(t + 0x280)) {
                C_0084A2C0 l = func_001F9D00(t + 0xC0);
                func_004E6290(&l);
            } else {
                func_004E6300();
            }
        }
    }
}
