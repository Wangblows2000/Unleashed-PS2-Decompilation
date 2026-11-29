#include "common.h"
struct T { char b[0x20]; };
extern f32 D_00873E90;
extern u8 D_00873E8C[4];
extern int D_00873CC4;
extern int D_00873CC0;
extern char D_0089C140[];
extern long D_00768C90[2];
extern int D_0089C930[4];
extern "C" void func_00536D20(T*, f32);
extern "C" void func_00536D60(T*);
extern "C" void func_00538270(void*, int, long, long);
extern "C" int func_005381A0(void*, int, int);
extern "C" void func_00538210(int);
extern "C" void func_005363E0(T*, int, int);
extern "C" void func_00536410(T*);
extern "C" void func_0051E9E0() {
    T t30;
    T t10;
    D_00873CC4 = 0;
    func_00536D20(&t10, D_00873E90);
    func_00536D60(&t10);
    func_00538270(D_0089C140, D_00873CC4++, 1,
        (long)D_00873E8C[0] | ((long)D_00873E8C[1] << 8) | ((long)D_00873E8C[2] << 16) | ((long)D_00873E8C[3] << 24) | ((long)0x3F800000 << 32));
    func_00538270(D_0089C140, D_00873CC4++, 0x47, 0x5000D);
    func_00538270(D_0089C140, D_00873CC4++, 0x4E, D_00768C90[0]);
    int r = func_005381A0(D_0089C140, 0x40, D_00873CC4);
    D_00873CC0 = r;
    func_00538210(r);
    func_005363E0(&t30, D_0089C930[0], 0);
    func_00536410(&t30);
}
