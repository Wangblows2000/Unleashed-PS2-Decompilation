#include "common.h"
extern "C" char D_007C2DD0[];
extern "C" int func_001788D0(int, int);
extern "C" void func_001F9760(void*, void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0(void* s) { func_001F9760(this, s); } virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_00192080(char* o) {
    if (func_001788D0(*(int*)(o + 0x37C), 0x49)) return C_0084A2C0(o + 0x440);
    return C_0084A2C0(D_007C2DD0);
}
