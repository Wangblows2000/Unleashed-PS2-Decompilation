#include "common.h"
extern "C" void func_0051F240();
extern "C" void* func_000FC7F0(int a);
extern "C" void func_005202E0(void* p);
extern "C" void func_0051F3C0(f32 a, f32 b, f32 c);
extern "C" void func_0051F680(int i, void* p, int f);
extern "C" void func_0051F3F0(int i, int f);
extern "C" void func_005202F0();
extern int D_00872DA0;
extern int D_00872D9C;
extern int D_00872D68;
struct Q { char pad[0xDC]; int fDC; };
struct O1104D0 { char pad[0x494]; f32 x, y, z; char pad2[0x4A4 - 0x4A0]; int n; char tab[1]; };
extern "C" void func_001104D0(O1104D0* o) {
    if (D_00872DA0 == 0) {
        func_0051F240();
        if (D_00872D68) {
            Q* q = (Q*)func_000FC7F0(0);
            if (q) func_005202E0((char*)q->fDC + 0x100);
        }
        func_0051F3C0(o->x, o->y, o->z);
        for (int i = 0; i < o->n; i++) {
            func_0051F680(i, (char*)o + i * 36 + 0x4A8, 1);
            func_0051F3F0(i, 1);
        }
        func_005202F0();
        D_00872D9C = 0;
        D_00872DA0 = 1;
    }
}
