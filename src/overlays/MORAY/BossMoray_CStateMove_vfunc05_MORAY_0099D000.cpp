#include "common.h"
struct Q { u8 unk0[0xA84]; f32 unkA84; u8 pad[0xBE8 - 0xA88]; s32 unkBE8; };
extern "C" Q* func_00164070();
extern "C" void func_00985C90(Q*);
extern "C" void func_00988630(Q*);
extern "C" f32 func_001640A0(void*);
extern "C" void func_00987A10(Q*);
extern "C" void BossMoray_CStateMove_vfunc05_MORAY(void* s) {
    Q* q = func_00164070();
    func_00985C90(q);
    func_00988630(q);
    q->unkA84 = q->unkA84 + func_001640A0(s);
    if (q->unkBE8 == 1) {
        q->unkA84 = 0;
        func_00987A10(q);
    }
}
