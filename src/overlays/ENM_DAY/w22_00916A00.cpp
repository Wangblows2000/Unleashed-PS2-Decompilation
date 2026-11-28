/* w22: ENM_DAY 0x00916A00. Dispatches on the state at +0x994 (1..8) to eight handlers taking this; 0 and out-of-range do nothing. Roles TENTATIVE. */
#include "common.h"
struct W22S { u8 unk0[0x994]; u32 unk994; };
extern "C" void func_00913390(void* a);
extern "C" void func_009139F0(void* a);
extern "C" void func_00913FC0(void* a);
extern "C" void func_00914590(void* a);
extern "C" void func_00914A40(void* a);
extern "C" void func_00915010(void* a);
extern "C" void func_00915D30(void* a);
extern "C" void func_009162A0(void* a);
extern "C" void func_00916A00(W22S* self) {
    switch (self->unk994) {
    case 1: func_00913390(self); break;
    case 2: func_009139F0(self); break;
    case 3: func_00913FC0(self); break;
    case 4: func_00914590(self); break;
    case 5: func_00914A40(self); break;
    case 6: func_00915010(self); break;
    case 7: func_00915D30(self); break;
    case 8: func_009162A0(self); break;
    }
}
