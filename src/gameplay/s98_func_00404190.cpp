#include "common.h"
extern "C" s32 func_00404310(void*, void*);
extern "C" s32 func_00404330(void*, void*);
extern "C" s32 func_00404370(void*, void*);
extern "C" s32 func_00404190(void* self, u8* a1) {
    s32 r = 0;
    for (s32 i = 0; i < 4; i++) {
        switch (*(s32*)(a1 + i * 8 + 0x84)) {
        case 1: r = func_00404310(self, a1 + i * 8 + 0x88); break;
        case 2: r = func_00404330(self, a1 + i * 8 + 0x88); break;
        case 3: r = func_00404370(self, a1 + i * 8 + 0x88); break;
        default: break;
        }
        if (r == 1) return 1;
    }
    return 0;
}
