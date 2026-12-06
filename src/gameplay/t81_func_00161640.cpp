#include "common.h"
struct O {
    u8 p0[0x20]; u8 m20[0x120 - 0x20]; s32 u120; u8 p124[0x140 - 0x124]; u8 m140[0x10]; u8 m150[0x14];
    u8 m164[4]; s32 u168; u8 p16C[0x190 - 0x16C]; s32 u190; u8 p194[0x1BC - 0x194]; f32 f1BC; f32 f1C0; u8 b1C4;
};
extern "C" s32 func_0039C900(O* o);
extern "C" s32 func_00441000(void* p, s32 a);
extern "C" void func_0067EB10(void* d, const void* s, u32 n);
extern "C" s32 func_00160AF0(void* p, s32 a);
extern "C" void func_00161880(O* o, void* p, s32 a, s32 b, s32 r, f32 g);
extern "C" void CNNExtractMotion_vfunc04(void* p);
static inline bool Check(O* o, s32 a) {
    if (!func_0039C900(o)) return false;
    if (!func_00441000(o->m140, a)) return false;
    return true;
}
extern "C" s32 func_00161640(O* o, s32 a, s32 b, f32 f, f32 g) {
    if (!Check(o, a)) return 0;
    if (o->u168 != 0 && f > 0.0f) {
        func_0067EB10(&o->u190, o->m164, 0x2C);
        o->u190 = 8;
        o->b1C4 = 1;
        o->f1BC = f;
        o->f1C0 = f;
    } else {
        o->b1C4 = 0;
    }
    func_00161880(o, o->m164, a, b, func_00160AF0(o->m150, a), g);
    CNNExtractMotion_vfunc04(o->m20);
    o->u120 = a;
    return 1;
}
