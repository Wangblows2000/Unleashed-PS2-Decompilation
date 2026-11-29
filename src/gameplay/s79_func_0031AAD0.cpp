#include "common.h"
extern "C" void func_002CDE00(void*, void*);
extern "C" void* func_0030FA80(void*, int*);
extern "C" void func_002CDA70(void*, void*);
extern "C" void func_002CA7B0(void*, int);
extern "C" void func_002CA740(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_002CA6E0(void*, int);
extern "C" void func_002CA680(void*, int);
extern "C" void func_000F98C0(void*, void*);
extern "C" char D_007D34A0[];
extern "C" int func_0031AAD0(void* self, int* p) {
    char t[0x10];
    char o[0x70];
    func_002CDE00(o, D_007D34A0);
    int* q = (int*)p[1];
    void* r = func_0030FA80(o, q);
    r = func_0030FA80(r, q + 1);
    r = func_0030FA80(r, q + 2);
    func_002CDA70(t, r);
    func_002CA7B0(o + 0x5C, -1);
    func_002CA740(o + 0x38, -1);
    func_000D2760(o + 0x28, -1);
    func_002CA6E0(o + 0xC, -1);
    func_002CA680(o, -1);
    func_000F98C0(self, t);
    func_000D2760(t, -1);
    return 0;
}
