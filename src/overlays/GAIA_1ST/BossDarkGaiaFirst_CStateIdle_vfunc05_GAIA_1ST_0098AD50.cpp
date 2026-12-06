#include "common.h"
struct Q { u8 unk0[0xFF6]; u8 unkFF6; u8 pad[0x1050 - 0xFF7]; f32 unk1050; };
extern "C" Q* func_00164070();
extern "C" f32 func_001640A0(void*);
extern "C" void func_00986210(Q*);
extern "C" void func_0098A980(Q*, s32);
extern "C" void BossDarkGaiaFirst_CStateIdle_vfunc05_GAIA_1ST(void* s) {
    Q* q = func_00164070();
    if (q->unkFF6 == 0) {
        if (q->unk1050 > 0.0f) {
            q->unk1050 = q->unk1050 - func_001640A0(s);
        }
        if (q->unk1050 <= 0.0f) {
            func_00986210(q);
            func_0098A980(q, 1);
        }
    }
}
