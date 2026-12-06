#include "common.h"
extern "C" void func_000D2990(void* a, void* b, s32 c, void* d, s32 e);
extern "C" u8 D_007676C0[];
extern "C" u8 D_007676D0[];
extern "C" u8 D_007676E0[];
extern "C" void clConsoleModel_vfunc02(u8* self) {
    if (self[0x4B8] == 1) {
        func_000D2990(self + 0x20, self, 0xC, D_007676C0, 0x3E8);
        func_000D2990(self + 0x4C, self, 0xD, D_007676D0, 0x3E8);
        func_000D2990(self + 0x78, self, 0xE, D_007676E0, 0x3E8);
    }
}
/* clConsoleModel_vfunc02 was func_004D53C0 (address 0x004D53C0); evidence: analysis/naming/names.csv */
