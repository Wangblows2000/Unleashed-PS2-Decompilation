#include "common.h"
extern "C" void func_005018E0();
extern "C" void func_00501900();
extern "C" void func_00501930();
extern "C" void func_00501A10();
extern "C" void func_005017F0();
extern "C" void func_005018B0();
extern "C" void func_00501A70();
extern "C" void func_00501A80();
extern "C" void func_00501AA0();
extern "C" int func_000E4220(void*);
extern "C" int PS2Skeleton_vfunc06() {
    void* t[13];
    t[0] = (void*)func_005018E0;
    t[1] = (void*)func_00501900;
    t[2] = (void*)func_00501930;
    t[3] = (void*)func_00501A10;
    t[4] = (void*)func_005017F0;
    t[5] = (void*)func_005018B0;
    t[6] = (void*)func_00501A70;
    t[7] = (void*)func_00501A80;
    t[8] = (void*)func_005018E0;
    t[9] = (void*)func_00501930;
    t[10] = (void*)func_00501900;
    t[11] = (void*)func_00501AA0;
    t[12] = (void*)func_00501AA0;
    return (u8)func_000E4220(t) != 0;
}
/* PS2Skeleton_vfunc06 was func_004FF430 (address 0x004FF430); evidence: analysis/naming/names.csv */
