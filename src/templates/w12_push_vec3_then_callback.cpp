// Family template generalising the hand match src/gameplay/func_00224210.cpp: copies a 12-byte vector (*pos)
// to the stack, allocates 12 bytes with func_00116E70(self, 12), copies the vector into it with
// func_0067EB10 (memcpy-like), then calls func_00117E60(self, func_@A0@, arg + 1). Register-proven:
// self=$a0, pos=$a2, arg=$a3; $a1 not read. TENTATIVE: names, callback type.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_PUSHVEC3
#define DEF_W12_PUSHVEC3
struct W12PVec3 { f32 x, y, z; };
extern "C" {
void* func_00116E70(void* self, s32 size);
void func_0067EB10(void* dst, const void* src, s32 size);
void func_00117E60(void* self, void (*cb)(void), s32 arg);
}
#endif
extern "C" void func_@A0@(void);
extern "C" void func_@SELF@(void* self, s32 unused, const W12PVec3* pos, s32 arg) {
    W12PVec3 v = *pos;
    func_0067EB10(func_00116E70(self, sizeof(W12PVec3)), &v, sizeof(W12PVec3));
    func_00117E60(self, func_@A0@, arg + 1);
}
