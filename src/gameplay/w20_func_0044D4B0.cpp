// Advances a float accumulator by rate * dt, clamps it to a limit, then counts a timer down and calls func_004165F0 when it reaches zero.
// Field names unknown.
#include "common.h"
extern "C" void func_004165F0(void* o);
struct Q { u8 pad[0x1A0]; f32 f1A0; u8 p2[0x224 - 0x1A4]; f32 f224; f32 f228; u8 p3[0x240 - 0x22C]; f32 f240; };
extern "C" void func_0044D4B0(Q* q, f32 dt) {
    q->f224 = q->f224 + q->f228 * dt;
    if (!(q->f224 < q->f1A0)) {
        q->f224 = q->f1A0;
        q->f240 -= dt;
        if (q->f240 < 0.0f) { q->f240 = 0.0f; func_004165F0(q); }
    }
}
