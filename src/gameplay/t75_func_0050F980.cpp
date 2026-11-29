#include "common.h"
struct E18 { s32 id; char pad[0x14]; };
extern "C" const E18 D_00815D80[];
extern "C" void func_00514430(void* p, s32 id);
extern "C" void func_0050F980(char* self) {
    func_00514430(self + 0x6B0, D_00815D80[0].id);
    func_00514430(self + 0x6B0, D_00815D80[1].id);
    func_00514430(self + 0x6B0, D_00815D80[2].id);
    func_00514430(self + 0x6B0, D_00815D80[3].id);
    func_00514430(self + 0x6B0, D_00815D80[5].id);
    func_00514430(self + 0x6B0, D_00815D80[6].id);
    func_00514430(self + 0x6B0, D_00815D80[7].id);
    func_00514430(self + 0x6B0, D_00815D80[8].id);
    func_00514430(self + 0x6B0, D_00815D80[9].id);
    func_00514430(self + 0x6B0, D_00815D80[10].id);
    func_00514430(self + 0x6B0, D_00815D80[11].id);
    *(u8*)(self + 0x154) = 3;
    *(u8*)(self + 0x100) = 0;
}
