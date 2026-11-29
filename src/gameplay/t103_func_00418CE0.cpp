#include "common.h"
extern "C" u8 D_00873654;
extern "C" u8 D_00873658;
extern "C" f32 D_00873640;
extern "C" f32 D_00873644;
extern "C" f32 D_00873648;
extern "C" u32 D_0087364C;
extern "C" u32 D_00873650;
extern "C" f32 func_00518920(u32 a);
extern "C" void func_00418CE0(u32 n, f32 dt) {
    if (!D_00873654) return;
    if (D_00873658 == 1) {
        D_00873650 = 180000;
        D_00873644 = 0.1f;
        if (D_00873640 < 0.1f) D_00873658 = 0;
    } else {
        D_00873644 = 0.5f;
        D_00873650 = 90000;
    }
    D_0087364C = (u32)((f32)D_0087364C + (f32)D_00873650 * dt);
    f32 sn = func_00518920(D_0087364C);
    if (n >= 6) n = 6;
    f32 s = 0.2f * sn;
    D_00873640 = (30.0f + 35.0f * (f32)n) * (s + D_00873644);
    D_00873648 = s + (0.1f + D_00873644);
}
