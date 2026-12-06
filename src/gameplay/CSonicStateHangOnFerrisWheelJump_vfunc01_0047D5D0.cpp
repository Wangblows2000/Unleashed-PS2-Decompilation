#include "common.h"
struct T62S47D { char pad[0x88]; u8 b88; };
extern "C" u8 D_008737F0;
extern "C" s32 D_008737F4;
extern "C" char D_00897FB0[];
extern "C" void func_000FAF80(void* o);
extern "C" void func_0047D6D0(T62S47D* s, void* o);
extern "C" s32 func_00161B80(T62S47D* s, void* p, void* o);
extern "C" s32 CSonicStateJumpBall_vfunc01(T62S47D* s, void* p);
static inline void* t62_obj(T62S47D* s) {
    if (!D_008737F0) {
        func_000FAF80(D_00897FB0);
        func_0047D6D0(s, D_00897FB0);
        D_008737F0 = 1;
    }
    return D_00897FB0;
}
extern "C" s32 CSonicStateHangOnFerrisWheelJump_vfunc01(T62S47D* s, void* p) {
    void* o = t62_obj(s);
    if (s->b88 == 0) {
        s->b88 = 1;
        D_008737F4++;
    }
    if (func_00161B80(s, p, o)) return 1;
    return CSonicStateJumpBall_vfunc01(s, p);
}
/* CSonicStateHangOnFerrisWheelJump_vfunc01 was func_0047D5D0 (address 0x0047D5D0); evidence: analysis/naming/names.csv */
