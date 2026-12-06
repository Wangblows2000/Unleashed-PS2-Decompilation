#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() {}
    virtual ~CVector_LANCER() {}
};
typedef CVector_LANCER V_t17;
struct O_0098C310 {
    u8 u0[0x60]; s32 u60; u8 p0[0x74 - 0x64]; f32 u74; f32 u78; u8 p1[0x80 - 0x7C];
    V_t17 u80; V_t17 u90; f32 uA0; f32 uA4; f32 uA8; f32 uAC; V_t17 uB0; V_t17 uC0; V_t17 uD0; V_t17 uE0;
    u8 p2[0x124 - 0xF0]; f32 u124; f32 u128;
};
extern "C" V_t17 func_00985EE0(const V_t17&, const V_t17&);
extern "C" V_t17 func_009865E0(const V_t17&, const V_t17&);
extern "C" V_t17 func_009865D0(const V_t17&, f32);
extern "C" V_t17 func_0098C4B0(const V_t17&, f32);
extern "C" V_t17 func_009865F0(const V_t17&, const V_t17&);
extern "C" void func_0098C310(O_0098C310* s) {
    if (s->u60 != 0) {
        if (s->u124 < s->u128) {
            s->u78 = s->uA0 + s->u124 * (s->uA4 - s->uA0) / s->u128;
            s->u74 = s->uA8 + s->u124 * (s->uAC - s->uA8) / s->u128;
            func_00985EE0(s->u80, func_009865F0(func_0098C4B0(func_009865D0(func_009865E0(s->uC0, s->uB0), s->u124), s->u128), s->uB0));
            func_00985EE0(s->u90, func_009865F0(func_0098C4B0(func_009865D0(func_009865E0(s->uE0, s->uD0), s->u124), s->u128), s->uD0));
        } else {
            s->u78 = s->uA4;
            s->u74 = s->uAC;
            func_00985EE0(s->u80, s->uC0);
            func_00985EE0(s->u90, s->uE0);
        }
    }
}
