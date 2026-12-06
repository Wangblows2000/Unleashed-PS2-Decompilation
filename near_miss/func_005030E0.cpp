// near miss: 47/58, float load order vs sb 0x287/sw 0x4 scheduling
#include "common.h"
extern "C" f32 D_007688D0 __attribute__((section(".data")));
extern "C" f32 D_007688D4 __attribute__((section(".data")));
extern "C" f32 D_007688D8 __attribute__((section(".data")));
struct P6_005030E0 {
    u8 b[6];
};
extern "C" void func_000D6700(void* p);
extern "C" void CAnalysisPadBase_vfunc02(void* p);
extern "C" void func_0066EB90(s32 a, s32 b, P6_005030E0* c);
extern "C" void func_0067ECC8(void* p, s32 c, u32 n);
inline void Zero_005030E0(void* p, s32 n) {
    u8* q = (u8*)p;
    s32 c = n;
    if (q) {
        do {
            *q++ = 0;
        } while (--c);
    }
}
extern "C" void func_005030E0(char* s) {
    if (*(s8*)(s + 0x286)) {
        P6_005030E0 p;
        Zero_005030E0(&p, 6);
        p.b[0] = 0;
        p.b[1] = 0;
        *(u8*)(s + 0x287) = 0;
        *(s32*)(s + 0x26C) = 0;
        func_0066EB90(*(s32*)(s + 0x288), *(s32*)(s + 0x28C), &p);
    }
    *(s32*)(s + 0x270) = 0;
    *(s32*)(s + 0x274) = 0;
    *(s32*)(s + 0x278) = 0;
    if (*(void**)(s + 0x27C)) {
        func_000D6700(*(void**)(s + 0x27C));
        *(void**)(s + 0x27C) = 0;
    }
    func_0067ECC8(s + 0x240, 0, 0x20);
    CAnalysisPadBase_vfunc02(s);
    *(u8*)(s + 0x10C) = 0;
    *(u8*)(s + 0x284) = 0;
    *(u8*)(s + 0x285) = 0;
    *(u8*)(s + 0x286) = 0;
    f32 x = D_007688D0;
    *(s32*)(s + 0x4) = 0;
    *(u8*)(s + 0x287) = 0;
    f32 y = D_007688D4;
    f32 z = D_007688D8;
    *(f32*)(s + 0x260) = x;
    *(f32*)(s + 0x264) = y;
    *(f32*)(s + 0x268) = z;
}
