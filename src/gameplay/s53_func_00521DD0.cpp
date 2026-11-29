#include "common.h"
extern "C" void func_00521160(int, int, f32, f32, f32);
struct P { int a; int b; f32 x, y, z; };
extern "C" void func_00521DD0(int a, int* q) {
    P* p = (P*)q[1];
    f32 x, y, z;
    int b = (int)q;
    switch (q[0]) {
    case 0xC3F:
        b = p->b;
        x = p->x;
        y = p->y;
        z = p->z;
        break;
    case 0xFF:
        b = p->b;
        x = p->x;
        y = p->y;
        z = p->z;
        break;
    case 0x17F:
        b = p->b;
        x = p->x;
        y = p->y;
        z = p->z;
        break;
    case 0x27F:
        b = p->b;
        x = p->x;
        y = p->y;
        z = p->z;
        break;
    }
    func_00521160(a, b, x, y, z);
}
