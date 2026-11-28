#include "common.h"
extern "C" s32 func_00681AF0(void* p);
extern "C" s32 func_00681DD8(void* a, void* b, s32 c);
struct G113D60 { char pad[0x6D0]; char* a; s32 na; char* b; s32 nb; };
extern G113D60* D_00872D94;
extern "C" void func_00113D60(char* t) {
    G113D60* g = D_00872D94;
    char* pa = g->a;
    char* pb = g->b;
    s32 v = func_00681AF0(t + 0x170);
    s32 i;
    *(u8*)(t + 0x2A) = 0;
    *(u8*)(t + 0x2B) = 0;
    if (*(s32*)(t + 0x4C) == 8) {
        *(u8*)(t + 0x2A) = 1;
        *(u8*)(t + 0x2B) = 1;
        for (i = 0; i < g->na; i++, pa += 0x20) {
            if (func_00681DD8(t + 0x170, pa, v) == 0) {
                *(u8*)(t + 0x2A) = 0;
                break;
            }
        }
    }
    for (i = 0; i < g->nb; i++, pb += 0x20) {
        if (func_00681DD8(t + 0x170, pb, v) == 0) {
            *(u8*)(t + 0x2B) = *(u8*)(t + 0x2B) ^ 1;
            break;
        }
    }
}
