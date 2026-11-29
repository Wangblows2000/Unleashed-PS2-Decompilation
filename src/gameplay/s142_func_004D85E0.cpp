#include "common.h"
struct F3 { f32 x, y, z; };
struct P { int a, b; };
struct P3 { P p[3]; };
struct Q3 { P p[3]; };
extern P3 D_007677D0;
extern F3 D_007677E8;
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_000DB830(void*, int);
extern "C" void func_000DB920(void*, int, int);
extern "C" void func_0020EE70(void*, void*, int);
extern "C" void func_004D85E0(char* self, void* h) {
    P a[3] = { {2,5}, {1,4}, {0,3} };
    func_000DB830(self + 0x370, 2);
    func_000FDA10(func_000FDA10(h, 2), a[*(int*)(self + 0x5C0)].a);
    char* r = func_000FDA10(func_000FDA10(h, 2), a[*(int*)(self + 0x5C0)].a);
    func_000DB920(self + 0x370, 0, *(int*)(r + 0x14));
    r = func_000FDA10(func_000FDA10(h, 2), a[*(int*)(self + 0x5C0)].b);
    func_000DB920(self + 0x370, 1, *(int*)(r + 0x14));
    F3 c = D_007677E8;
    r = func_000FDA10(func_000FDA10(h, 2), ((int*)&c)[*(int*)(self + 0x5C0)]);
    func_0020EE70(self + 0x6D0, self + 0x370, *(int*)(r + 0x14));
}
