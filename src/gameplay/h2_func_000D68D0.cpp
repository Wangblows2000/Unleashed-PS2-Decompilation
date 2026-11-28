#include "common.h"
extern u8 D_00872C98;
extern u8 D_00872C90[8];
extern u8 D_00877280[];
extern "C" void func_000D5560(void* p);
extern "C" void func_000D68D0(void) {
    u8 k = D_00872C98;
    u8 i = D_00872C90[k];
    func_000D5560(D_00877280 + i * 48);
}
