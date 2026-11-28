#include "common.h"
extern "C" f32 func_001F7E30(void);
extern "C" void func_003D8670(f32 f, u8* p);
extern "C" s32 func_003D8780(u8* p);
extern "C" void func_003C5680(u8* self) {
    f32 f = func_001F7E30();
    func_003D8670(f, self + 0x27C);
    if (func_003D8780(self + 0x27C) == 0) {
        *(u8*)(self + 0x294) = 2;
        *(u8*)(self + 0x295) = 0;
    }
}
