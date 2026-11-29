#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" s32 D_00872CF0;
extern "C" s32 func_000E77C0(void* p);
extern "C" void func_000EE490(void* p, s32 i, s32 f);
struct Item { s32 v; char pad[0x2C]; };
struct Self { char pad0[0x1A8]; Item items[2]; char pad208[0x5B0 - 0x208]; char sub[4]; };
extern "C" s32 func_000EE330(Self* self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (func_000E77C0(D_0087F7B0) >= self->items[i].v) break;
    }
    if (i == 2) return 0;
    for (i = 0; i <= 3; i++) func_000EE490(self->sub, i, i != func_000E77C0(D_0087F7B0));
    for (i = 0; i < 2; i++) {
        if (i + func_000E77C0(D_0087F7B0) <= 3) {
            s32 j;
            for (j = 0; j < 2; j++) {
                if (self->items[j].v == i + func_000E77C0(D_0087F7B0)) break;
            }
            if (j == 2) {
                D_00872CF0 = i + func_000E77C0(D_0087F7B0);
                return 1;
            }
        } else {
            return 0;
        }
    }
    return 0;
}
