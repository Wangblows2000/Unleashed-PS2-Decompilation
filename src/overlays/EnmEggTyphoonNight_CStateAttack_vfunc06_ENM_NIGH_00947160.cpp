#include "common.h"
extern "C" char* func_00164070();
extern "C" void func_00942390(char* s);
extern "C" void func_00942260(char* s);
extern "C" s32 func_00943280(char* p, s32 a, s32 b, s32 c);
extern "C" s32 func_00680488();
extern "C" void EnmEggTyphoonNight_CStateAttack_vfunc06_ENM_NIGH() {
    char* s = func_00164070();
    func_00942390(s);
    func_00942260(s);
    func_00943280(s, 0x43EAE, 1, *(s32*)(s + 0xC84));
    *(s32*)(s + 0xC84) = -1;
    f32 mx = *(f32*)(s + 0x9F0);
    f32 mn = *(f32*)(s + 0x9F4);
    if (mn >= mx) {
        *(f32*)(s + 0xA7C) = 0.0f;
    } else {
        f32 t = 0.1f * (f32)(func_00680488() % (s32)(10.0f * (mx - mn)));
        *(f32*)(s + 0xA7C) = mn + t;
    }
}
