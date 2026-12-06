#include "common.h"
extern "C" void GimSonicCollision2_SetSlidingQTEState(char*, s32);
extern "C" void GimSonicCollision2_SendQuickStepQTE(char*, u8, s32);
extern "C" void func_00691B10(char* p) {
    s32 t = *(u8*)(p + 0x1AC);
    switch (t) {
    case 0: GimSonicCollision2_SetSlidingQTEState(p, 0); break;
    case 1: case 2: GimSonicCollision2_SendQuickStepQTE(p, (u8)t, 0); break;
    }
}
