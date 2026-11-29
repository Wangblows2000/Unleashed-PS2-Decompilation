#include "common.h"
struct O {
    char p0[0x90]; s32 f90; u8 f94, f95; char p1[6]; u8 f9C; s8 f9D; u8 f9E; s8 f9F;
    char p2[0xAC - 0xA0]; s32 fAC[5]; s32 fC0, fC4, fC8, fCC, fD0, fD4;
    char p3[0x154 - 0xD8]; u8 f154, f155, f156, f157, f158, p159, f15A, f15B, f15C, f15D;
};
extern "C" void func_005150B0(void* t);
extern "C" void func_0050A6D0(O* t) {
    t->f90 = 0;
    t->f94 = 0;
    t->f95 = t->f94;
    t->f9C = 0;
    t->f9D = 0;
    t->f9E = 0;
    t->f9F = t->f9D;
    t->fC0 = -999;
    t->fC4 = -999;
    t->fC8 = -999;
    t->fCC = -999;
    t->fD0 = -999;
    t->fD4 = -999;
    t->f154 = 0;
    t->f155 = 0;
    t->f156 = 0;
    t->f157 = 0;
    t->f158 = 0;
    t->f15A = 0;
    t->f15B = 0;
    t->f15C = 0;
    t->f15D = 0;
    for (u32 i = 0; i < 4; i++) t->fAC[i] = -999;
    t->fAC[4] = -999;
    func_005150B0(t);
}
