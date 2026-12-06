#include "common.h"
struct P_00474B00 { f32 a[3]; f32 b[3]; };
struct S_00474B00 { char pad[0x5AC]; u32 cnt; };
extern "C" s32 func_00474B00(S_00474B00* s, P_00474B00 p) {
    s->cnt++;
    if (s->cnt > 2) {
        s->cnt = 0;
        return 0;
    }
    return (s32)p.b[s->cnt];
}
