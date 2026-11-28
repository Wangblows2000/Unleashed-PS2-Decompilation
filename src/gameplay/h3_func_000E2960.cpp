/*
 * func_000E2960 -- SLUS_218.46, 0x000E2960, 92 bytes. Names are placeholders.
 * Element e = *(p+8) + idx*28. Flag byte at q+0xE8 selects virtual slot 6 (with n=7) or slot 7 (with n=idx) of self.
 * TENTATIVE: parameter types and names; class layout; meaning of slots.
 */
#include "common.h"
class V { public: char pad[0x114]; virtual void v0(void* a, void* b, s32 c); virtual void v1(void* a, void* b, s32 c); virtual void v2(void* a, void* b, s32 c); virtual void v3(void* a, void* b, s32 c); virtual void v4(void* a, void* b, s32 c); virtual void v5(void* a, void* b, s32 c); virtual void v6(void* a, void* b, s32 c); virtual void v7(void* a, void* b, s32 c); };
extern "C" void func_000E2960(void* self, u8* p, u8* q, s32 idx) {
    u8* e = *(u8**)(p + 8) + idx * 28;
    if (q[0xE8] != 0) {
        ((V*)self)->v6(self, e, 7);
    } else {
        ((V*)self)->v7(self, e, idx);
    }
}
