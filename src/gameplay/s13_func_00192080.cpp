#include "common.h"
extern "C" char D_007C2DD0[];
extern "C" int func_001788D0(int, int);
extern "C" void func_001F9760(void*, void*);
class CVector { public: char pad[0xC]; CVector(void* s) { func_001F9760(this, s); } virtual ~CVector() {} };
extern "C" CVector func_00192080(char* o) {
    if (func_001788D0(*(int*)(o + 0x37C), 0x49)) return CVector(o + 0x440);
    return CVector(D_007C2DD0);
}
