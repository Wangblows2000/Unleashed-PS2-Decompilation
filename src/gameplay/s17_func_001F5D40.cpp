#include "common.h"
struct P8 { char b[8]; };
struct L { char b[16]; };
extern void* D_00872F70;
extern "C" {
void func_0011AAD0(void*, P8);
void func_001F5C10(L*, int, int, int);
void func_00119B60(void*, int);
void func_001F4770(void*, L*);
void func_001F4700(L*, int);
}
extern "C" int func_001F5D40(void* self, char* p, int a, int b, int c) {
    L l;
    func_0011AAD0(D_00872F70, *(P8*)(p + 4));
    func_001F5C10(&l, a, b, c);
    func_00119B60(D_00872F70, 1);
    func_001F4770(self, &l);
    func_001F4700(&l, -1);
    return 0;
}
