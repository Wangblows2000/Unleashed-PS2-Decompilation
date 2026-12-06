// near miss: 6/37, second-call return 0 and else float compare block layout differ
#include "common.h"
extern "C" u8 D_00871A74;
extern "C" char D_0087F7B0[];
extern "C" s32 func_0010D300(void*);
extern "C" s32 func_0010D340(void*);
struct S { char p0[0x148]; f32 f148; f32 f14C; };
extern "C" int func_00333800(S* s) {
    if (!func_0010D300(D_0087F7B0)) {
        if (func_0010D340(D_0087F7B0)) return 0;
        int r;
        if (D_00871A74) {
            if (!(s->f148 < s->f14C)) return 1;
            r = 0;
        } else {
            if (s->f148 < s->f14C) r = 0; else r = 1;
        }
        return r;
    }
    return 0;
}
