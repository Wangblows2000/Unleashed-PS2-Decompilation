#include "common.h"
struct Tbl { char pad[0x3C94]; s32 flag[7]; };
extern "C" Tbl* func_00420340();
extern "C" void func_003710C0(void* self);
static inline s32 flip(s32 v) {
    switch (v) {
    case 0: return 1;
    case 1: return 0;
    }
    return 0;
}
extern "C" void func_0036CF60(void* self, s32 i) {
    if (i < 0 || i > 6) return;
    func_00420340()->flag[i] = flip(func_00420340()->flag[i]);
    func_003710C0(self);
}
