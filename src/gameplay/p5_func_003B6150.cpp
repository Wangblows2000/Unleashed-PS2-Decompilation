#include "common.h"
extern "C" void* D_00872F48;
extern "C" char D_007F0458[];
extern "C" char D_007EFED8[];
extern "C" s32 func_001ED7D0(void* p, s32 a, s32 b);
extern "C" s32 func_002173B0(void* p, const char* s);
extern "C" s32 func_00217440(void* p, const char* s, const char* t);
static inline bool check_003B6150(u8* self) {
    if (func_001ED7D0(D_00872F48, 0, 0) == 1 && func_002173B0(*(void**)(self + 0x86C), D_007F0458) == 0 &&
        func_00217440(*(void**)(self + 0x86C), D_007F0458, D_007EFED8) != 0) {
        return true;
    }
    return false;
}
extern "C" s32 func_003B6150(u8* self) {
    if (self[0xC60] == 0 && !check_003B6150(self) && self[0xA45] != 0 && self[0xBFC] >= 2) return 1;
    return 0;
}
