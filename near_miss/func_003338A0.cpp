// near miss: 13/37, branch polarity after calls; compiler folds float tests into xori
#include "common.h"
extern "C" u8 D_00871A78;
extern "C" char D_0087F7B0[];
extern "C" s32 func_0010D300(void*);
extern "C" s32 func_0010D340(void*);
struct T { char p[0x13C]; f32 a; f32 b; };
extern "C" bool func_003338A0(T* t) {
    if (func_0010D300(D_0087F7B0)) return false;
    if (func_0010D340(D_0087F7B0)) return false;
    if (D_00871A78) {
        if (t->a < t->b) return false;
        return true;
    }
    if (t->a < t->b) return false;
    return true;
}
