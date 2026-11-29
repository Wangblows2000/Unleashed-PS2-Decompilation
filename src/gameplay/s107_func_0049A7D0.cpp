#include "common.h"
extern "C" void func_001C57E0(void* o, s32 f);
extern "C" void func_001642A0(void* d, void* s);
extern "C" void func_00168770(void* d, void* s);
extern char D_00898210[], D_008801B0[], D_00880170[], D_00880CA0[], D_00880C80[], D_00898230[], D_008981F0[];
extern "C" void func_0049A7D0(char* self, s32 f) {
    func_001C57E0(self, f);
    func_001642A0(self + 0x178, D_00898210);
    func_00168770(self + 0x1D0, D_008801B0);
    func_00168770(self + 0x208, D_008801B0);
    func_00168770(self + 0x2F0, D_00880170);
    func_00168770(self + 0x328, D_00880170);
    if (f) {
        func_001642A0(self + 0x240, D_00880CA0);
        func_001642A0(self + 0x298, D_00880C80);
    } else {
        func_001642A0(self + 0x240, D_00898230);
        func_001642A0(self + 0x298, D_008981F0);
    }
}
