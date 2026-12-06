#include "common.h"
extern "C" {
void func_00501FC0();
void func_00501F30();
void func_00502050();
void func_00502080();
void func_00502140();
void func_00502180();
void func_00502150();
void func_00502170();
void func_00502230();
void func_005023E0();
void func_00502400();
void func_00502450();
void func_00502480();
void func_00502630();
void func_00502590();
void func_00502410();
void func_00502440();
struct T116 { void* f[0x4C/4]; };
void func_006819D8(void*, const char*);
int func_000E3D60(void*);
extern const char D_00815BC8[];
bool PS2Skeleton_vfunc08() {
    struct L { T116 t; char x[0x20]; } l;
    l.t.f[0] = (void*)func_00501FC0;
    l.t.f[2] = (void*)func_00501F30;
    l.t.f[4] = (void*)func_00502050;
    l.t.f[5] = (void*)func_00502080;
    l.t.f[6] = (void*)func_00502140;
    l.t.f[9] = (void*)func_00502180;
    l.t.f[7] = (void*)func_00502150;
    l.t.f[8] = (void*)func_00502170;
    l.t.f[10] = (void*)func_00502230;
    l.t.f[11] = (void*)func_005023E0;
    l.t.f[12] = (void*)func_00502400;
    l.t.f[13] = (void*)func_00502450;
    l.t.f[14] = (void*)func_00502480;
    l.t.f[15] = (void*)func_00502630;
    l.t.f[16] = (void*)func_00502590;
    l.t.f[17] = (void*)func_00502410;
    l.t.f[18] = (void*)func_00502440;
    func_006819D8(l.x, D_00815BC8);
    return (u8)func_000E3D60(&l.t) != 0;
}
}
/* PS2Skeleton_vfunc08 was func_004FF4D0 (address 0x004FF4D0); evidence: analysis/naming/names.csv */
