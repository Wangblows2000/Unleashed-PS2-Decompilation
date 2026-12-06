#include "common.h"
struct PM50 { s32 w[3]; };
struct T5033C0 {
    char pad0[4];
    s32 w4;
    char pad8[0x10C - 8];
    u8 b10C;
    char pad10D[0x240 - 0x10D];
    char o240[0x20];
    PM50 pm260;
    s32 w26C;
    s32 w270;
    s32 w274;
    s32 w278;
    void* p27C;
    char pad280[0x284 - 0x280];
    s8 b284;
    s8 b285;
    s8 b286;
    s8 b287;
    s32 w288;
    s32 w28C;
};
extern "C" PM50 D_007688D0;
extern "C" PM50 D_007688E0;
extern "C" PM50 D_007688F0;
extern "C" s32 func_0066E6E0(s32, s32);
extern "C" s32 func_0066E578(s32, s32);
extern "C" void func_0066EC58(s32, s32, char*);
extern "C" void func_0066EB90(s32, s32, char*);
extern "C" void func_000D6700(void*);
extern "C" void func_0067ECC8(void*, s32, u32);
extern "C" void CAnalysisPadBase_vfunc02(void*);
inline void* operator new[](unsigned int, void* p) { return p; }
extern "C" void func_005033C0(T5033C0* s) {
    switch (func_0066E6E0(s->w288, s->w28C)) {
    case 0:
        if (s->b284 != 0) {
            char buf2[6] = { 0x00, 0x01, (char)0xFF, (char)0xFF, (char)0xFF, (char)0xFF };
            if (func_0066E578(s->w288, s->w28C) == 6) {
                s->b286 = 1;
                func_0066EC58(s->w288, s->w28C, buf2);
            }
            s->pm260 = D_007688F0;
        } else {
            s->pm260 = D_007688E0;
        }
        break;
    case 1:
        if (s->b286 != 0) {
            char buf[6];
            new (buf) char[6]();
            buf[0] = 0;
            buf[1] = 0;
            s->b287 = 0;
            s->w26C = 0;
            func_0066EB90(s->w288, s->w28C, buf);
            s->w270 = 0;
        } else {
            s->w270 = 0;
        }
        s->w274 = 0;
        s->w278 = 0;
        if (s->p27C) {
            func_000D6700(s->p27C);
            s->p27C = 0;
        }
        func_0067ECC8(s->o240, 0, 0x20);
        CAnalysisPadBase_vfunc02(s);
        s->b10C = 0;
        s->b284 = 0;
        s->b285 = 0;
        s->b286 = 0;
        s->b287 = 0;
        s->w4 = 0;
        s->pm260 = D_007688D0;
        break;
    case 2:
        break;
    }
}
