#include "common.h"
extern "C" u8 D_0087F7B0[];
extern "C" s32 D_0087F7B4[];
extern "C" s32 func_00420B30(void*, s32);
extern "C" void func_00420AD0(void*, s32, s32);
extern "C" s32 func_0010D330(void*);
extern "C" void func_002C5C30(u32, s32, s32, s32);
extern "C" void func_001EDDE0(char* self, s32 id) {
    if (func_00420B30(self + 0x624, id) != 1) return;
    if (func_00420B30(self + 0x11B8, id)) return;
    func_00420AD0(self + 0x11B8, id, 1);
    if (func_0010D330(D_0087F7B0)) {
        func_002C5C30(0xA0AA9, 0, 0, 0);
        return;
    }
    switch (D_0087F7B4[0]) {
    case 0: func_002C5C30(0x10CA9, 0, 0, 0); break;
    case 1: func_002C5C30(0x120EA9, 0, 0, 0); break;
    case 2: func_002C5C30(0x410A9, 0, 0, 0); break;
    case 3: func_002C5C30(0xD12A9, 0, 0, 0); break;
    case 4: func_002C5C30(0x914A9, 0, 0, 0); break;
    case 5: func_002C5C30(0xF16A9, 0, 0, 0); break;
    case 6: func_002C5C30(0x1718A9, 0, 0, 0); break;
    }
}
