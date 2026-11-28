#include "common.h"
class V { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual int v8(int, int*); };
extern "C" char D_007CB0D0[];
extern "C" void func_00280050(int**);
extern "C" int func_0051ED40(int);
extern "C" int func_0028DEF0(int, char*, int);
extern "C" void func_0051ED60(void*, int, int);
extern "C" int func_00280200(char* self) {
    int* it;
    func_00280050(&it);
    int n = *it;
    int m = func_0028DEF0(func_0051ED40(n), D_007CB0D0, 0xA8);
    *(int*)(self + 0xC) = m;
    func_0051ED60(self + 0x10, n, m);
    return ((V*)self)->v8(*(int*)(self + 0x10), it) >= 0;
}
