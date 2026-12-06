#include "common.h"
extern "C" f32 D_008709B0;
extern "C" const u8 D_00873474 __attribute__((section(".sdata")));
extern "C" s32 func_00216E60(void*);
extern "C" void func_00218440(void*, f32);
struct O_3B3290 {
    char pad0[0x474];
    char sub[0xA78 - 0x474];
    f32 t;
};
extern "C" void func_003B3290(O_3B3290* o, f32 v) {
    if (D_00873474) {
        if (o->t > 0.0f) {
            f32 n = o->t - D_008709B0;
            o->t = n;
            if (n < 0.0f) o->t = 0.0f;
        }
        if (func_00216E60(o->sub)) {
            func_00218440(o->sub, v);
        }
    }
}
