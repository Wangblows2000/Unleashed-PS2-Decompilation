#include "common.h"
extern "C" void func_001642A0(void* a, void* b);
extern "C" void func_00168770(void* a, void* b);
extern "C" char D_008801F0[], D_008801B0[], D_00880170[], D_00880CA0[], D_00880C80[], D_00880190[], D_00880150[];
extern "C" void func_001CAA90(char* self, int f) {
    func_001642A0(self + 0x178, D_008801F0);
    func_00168770(self + 0x1D0, D_008801B0);
    func_00168770(self + 0x208, D_008801B0);
    func_00168770(self + 0x2F0, D_00880170);
    func_00168770(self + 0x328, D_00880170);
    if (f) {
        func_001642A0(self + 0x240, D_00880CA0);
        func_001642A0(self + 0x298, D_00880C80);
    } else {
        func_001642A0(self + 0x240, D_00880190);
        func_001642A0(self + 0x298, D_00880150);
    }
}
