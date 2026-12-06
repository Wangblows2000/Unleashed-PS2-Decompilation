#include "common.h"
struct Obj { void* vt; char pad[0x84]; u8 b88; };
extern "C" u8 D_0085A4F0[];
extern "C" u8 D_0084E040[];
extern "C" s32 D_008737F4;
extern "C" u8 D_008737F0;
extern "C" char D_00897FB0[];
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000FAF80(void* p);
extern "C" void func_00178550(Obj* p, s32 a);
extern "C" void CSonicStateJumpBall_vfunc02(Obj* p);
inline void BaseDtor(Obj* p) {
    if (p) {
        p->vt = D_0084E040;
        CSonicStateJumpBall_vfunc02(p);
        func_00178550(p, 0);
    }
}
extern "C" Obj* CSonicStateJumpBall_Destruct2(Obj* p, s16 f) {
    if (p) {
        p->vt = D_0085A4F0;
        if (p->b88) {
            if (D_008737F4 > 0) {
                if (--D_008737F4 == 0) {
                    func_000FAF80(D_00897FB0);
                    D_008737F0 = 0;
                }
                p->b88 = 0;
            }
        }
        CSonicStateJumpBall_vfunc02(p);
        BaseDtor(p);
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
/* CSonicStateJumpBall_Destruct2 was func_0047D720 (address 0x0047D720); evidence: analysis/naming/names.csv */
