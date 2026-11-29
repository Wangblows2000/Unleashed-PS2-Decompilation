#include "common.h"
extern "C" s32 D_007605D8[];
extern "C" s32 D_007605DC[];
extern "C" s32 D_00760584[];
extern "C" s32 D_00760588[];
extern "C" char* func_00420340();
extern "C" void func_00368F10(void* self, s32 v);
extern "C" void func_0036D0A0(void* self, s32 v);
extern "C" void func_0036C240(void* self, s32 a, s32 b);
extern "C" void func_00368E10(void* self, s32 a, s32 b) {
    if (a < D_007605D8[0] || D_007605DC[0] < a) return;
    if (b < D_00760584[0] || D_00760588[0] < b) return;
    func_00368F10(self, *(s32*)(func_00420340() + 0x35C8));
    if (!(a < D_007605D8[0] || D_007605DC[0] < a))
        *(s32*)(func_00420340() + 0x35C8) = a;
    func_0036D0A0(self, b);
    func_0036C240(self, 0x10, 0);
}
