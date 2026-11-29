#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099C5C0[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            __register_global_object(D_0099C5D0, (void*)func_002AF400, D_0099C5C0);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    return D_00873234;
}
struct L {
    s32 u0; s32 u4; s32 u8; s32 uC; s32 u10; f32 x14, y18, z1C; s32 i20, i24, i28;
    L() { char* q = (char*)this; int n = 0x2C; if (q) { do { *q++ = 0; } while (--n); } }
};
struct M { u8 b[0x40]; };
extern "C" void func_0098C600(void*, L*, s32, L*);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" void func_00112080(s32, s32, s32, s32);
extern "C" void func_0024B5B0(f32);
extern "C" void func_0024B5E0(f32, f32);
extern "C" void func_001FA0A0(M*);
extern "C" void func_001F9D70(M*, const void*);
extern f32 D_00999F90[];
#define F(o) (*(f32*)(s + (o)))
#define I(o) (*(s32*)(s + (o)))
extern "C" s32 func_00989DA0(char* s) {
    if (0.0f < F(0xE74)) {
        if (F(0xF04) + F(0xC40) < F(0xBA4)) {
            func_002C5D30(0x924AE, s + 0xF00, 0.0f, 0, 0);
            func_00112080(I(0x9B8), 0, I(0x994) + 1, 0);
            func_0024B5B0((f32)100000 * D_00999F90[0]);
            func_0024B5E0(F(0xBDC), F(0xBE0));
            func_002C5D30(0x824AE, s + 0xF00, 0.0f, 0, 0);
            M m;
            func_001FA0A0(&m);
            func_001F9D70(&m, s + 0xBA0);
            {
                L l;
                l.u4 = (s32)&m;
                l.uC = func_002AF780(mgr(), 0xB7, &m, 0, 1);
                l.u10 = 0xB7;
                l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
                l.i20 = 0; l.i24 = 0; l.i28 = 0;
            }
            M m2;
            L l2;
            l2.u8 = (s32)(s + 0x1040);
            l2.uC = func_002AF780(mgr(), 0xB4, &m2, 0, 1);
            l2.u10 = 0xB4;
            l2.x14 = 0.0f; l2.y18 = 0.0f; l2.z1C = 0.0f;
            l2.i20 = 0; l2.i24 = 0; l2.i28 = 0;
            func_0098C600(s + 0x1080, &((L*)I(0x1088))[I(0x1084)], 1, &l2);
            return 1;
        }
        return 0;
    }
    return 0;
}
