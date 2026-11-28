#include "common.h"
struct V4 { f32 x, y, z, w; };
extern "C" V4* func_00312BF0(int);
extern "C" int func_00317830(int);
extern "C" void func_001FA130(int, int, V4*, int);
extern "C" void func_0030B570(int* self, int a, int b, int c) {
    V4* q = func_00312BF0(b);
    V4 v;
    v.x = q->x; v.y = q->y; v.z = q->z; v.w = q->w;
    int r1 = func_00317830(a);
    int r2 = func_00317830(c);
    func_001FA130(*self, r1, &v, r2);
}
