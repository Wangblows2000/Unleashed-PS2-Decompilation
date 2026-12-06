#include "common.h"
struct O_0091E350 {
    u8 pad0[0x4B0];
    u8 u4B0[0x20];
    u8 u4D0[0x594 - 0x4D0];
    void* p594;
    u8 pad598[0xA88 - 0x598];
    u8 uA88[0xA98 - 0xA88];
    u8 uA98[0xC80 - 0xA98];
    s32 iC80;
    s32 iC84;
    u8 padC88[0xD28 - 0xC88];
    s32 iD28;
};
extern "C" s32 D_00873190;
extern "C" void func_00388EE0(void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9880(void* m, void* p, u32 a, s32 b, s32 c);
extern "C" void func_002F39F0(void* p);
extern "C" void EnmBigChaser_vfunc05_ENM_DAY(O_0091E350* self) {
    if (self->iC80) {
        if (self->iC84) {
            if (self->iD28 > 0) {
                if (self->iD28 % 8 >= 3) {
                    D_00873190 = 1;
                }
                self->iD28--;
            }
            func_00388EE0(self->uA88);
            func_000D9530(self->u4B0);
            func_000D9880(self->u4D0, self->p594, 0x80000000, 0, 1);
            D_00873190 = 0;
        }
        func_002F39F0(self->uA98);
    }
}
