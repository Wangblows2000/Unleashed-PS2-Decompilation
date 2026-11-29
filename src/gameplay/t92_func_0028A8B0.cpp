#include "common.h"
typedef u32 Col;
struct V20 { char pad0[8]; Col col; char padC[8]; };
struct V12 { char pad0[8]; Col col; };
struct Self {
    char pad0[0x24];
    Col f24;
    char pad28[0x88 - 0x28];
    s32 n88;
    void* src;
    void* dst;
    s32 f94;
};
extern "C" void func_0028A8B0(Self* s) {
    Col k = s->f24;
    if (s->f94) {
        V20* src = (V20*)s->src;
        s32 n = 0;
        V20* dst = (V20*)s->dst;
        for (s32 i = 0; i < s->n88; i++) {
            for (s32 j = 0; j < 4; j++) {
                Col c = src[n].col;
                for (s32 b = 0; b < 4; b++) ((u8*)&c)[b] = ((u8*)&c)[b] * ((u8*)&k)[b] / 255;
                dst[n].col = c;
                n++;
            }
        }
    } else {
        V12* src = (V12*)s->src;
        s32 n = 0;
        V12* dst = (V12*)s->dst;
        for (s32 i = 0; i < s->n88; i++) {
            for (s32 j = 0; j < 4; j++) {
                Col c = src[n].col;
                for (s32 b = 0; b < 4; b++) ((u8*)&c)[b] = ((u8*)&c)[b] * ((u8*)&k)[b] / 255;
                dst[n].col = c;
                n++;
            }
        }
    }
}
