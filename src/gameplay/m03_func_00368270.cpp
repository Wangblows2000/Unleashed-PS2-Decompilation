#include "common.h"
struct T368 {
    char pad0[0x3490];
    s16 a3490[7];
    s16 a349E[7];
    s16 a34AC[7];
    s16 s34BA;
    s16 s34BC;
};
extern "C" s32 D_007605FC[];
extern "C" s32 D_00760600[];
extern "C" s32 D_00760608[];
extern "C" s32 D_0076060C[];
extern "C" T368* func_00420340();
extern "C" void func_00368270(void* self, s32 idx, s32 kind, s16 val) {
    if (idx < D_007605FC[0] || D_00760600[0] < idx) return;
    if (kind < D_00760608[0] || D_0076060C[0] < kind) return;
    switch (kind) {
    case 0:
        func_00420340()->a3490[idx] = val;
        break;
    case 1:
        func_00420340()->a349E[idx] = val;
        break;
    case 2:
        func_00420340()->s34BA = val;
        break;
    case 3:
        func_00420340()->s34BC = val;
        break;
    case 4:
        func_00420340()->a34AC[idx] = val;
        break;
    case 5:
    case 6:
        break;
    }
}
