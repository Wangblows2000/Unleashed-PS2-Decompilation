#include "common.h"
struct S00185E20 {
    char pad0[0x37C];
    s32 f37C;
    char pad380[0x5F0 - 0x380];
    f32 f5F0;
};
extern "C" s32 func_001788D0(s32 a, s32 b);
extern "C" void func_00178820(s32 a, s32 b);
extern "C" void func_0016E210(S00185E20* s, s32 a);
extern "C" void func_00185E20(S00185E20* s, const f32* dt) {
    if (func_001788D0(s->f37C, 9)) {
        f32 v = s->f5F0;
        if (v != -1.0f && v > 0.0f) {
            v = v - *dt;
            s->f5F0 = v;
            if (v <= 0.0f) {
                if (func_001788D0(s->f37C, 9)) {
                    func_00178820(s->f37C, 9);
                    s->f5F0 = -1.0f;
                    func_0016E210(s, 1);
                }
            }
        }
    }
}
