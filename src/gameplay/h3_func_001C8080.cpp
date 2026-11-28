/*
 * func_001C8080 -- SLUS_218.46, 0x001C8080, 76 bytes. Names are placeholders.
 * TENTATIVE: parameter types and names; meaning of fields and callees.
 */
#include "common.h"
extern "C" s32 func_001E6A50(void* a, void* b);
extern "C" s32 func_001E7410(void* a);
extern "C" void func_001C8080(u8* self, u8* a1) {
    if (func_001E6A50(*(void**)(self + 0x170), a1) != 0) {
        u8 c = (u8)func_001E7410(*(void**)(self + 0x170));
        *(u8*)(*(u8**)(a1 + 0x10)) = c;
    }
}
