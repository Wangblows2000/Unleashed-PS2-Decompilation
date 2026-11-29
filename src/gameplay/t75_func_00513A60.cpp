#include "common.h"
struct E18 { s32 id; char pad[0x14]; };
extern "C" const E18 D_00815D80[];
extern "C" const s32 D_00816550[];
extern "C" void func_00514430(void* p, s32 id);
extern "C" void func_00513A60(char* o) {
    char* self = *(char**)(o + 0x50);
    func_00514430(self + 0x6B0, D_00815D80[36].id);
    func_00514430(self + 0x6B0, D_00815D80[37].id);
    func_00514430(self + 0x6B0, D_00815D80[41].id);
    if (*(s8*)(self + 0xD8) != -1) func_00514430(self + 0x6B0, D_00816550[*(s8*)(self + 0xD8)]);
    if (*(s8*)(self + 0xD9) != -1) func_00514430(self + 0x6B0, D_00816550[*(s8*)(self + 0xD9)]);
    if (*(s8*)(self + 0xDA) != -1) func_00514430(self + 0x6B0, D_00816550[*(s8*)(self + 0xDA)]);
    *(u8*)(self + 0x157) = 3;
}
