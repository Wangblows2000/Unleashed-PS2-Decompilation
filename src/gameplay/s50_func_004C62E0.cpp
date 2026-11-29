#include "common.h"
extern "C" void* func_001ED970(void* p);
extern "C" void func_003AF5D0(void* p, s32 n);
extern "C" void* D_00872F48;
extern "C" void func_004C62E0(u8* self) {
    s32 cnt = 0;
    u32 i;
    for (i = 0; i < self[0x262]; i++) {
        if (self[0x263] & (1 << i)) cnt++;
    }
    func_003AF5D0(func_001ED970(D_00872F48), cnt);
}
