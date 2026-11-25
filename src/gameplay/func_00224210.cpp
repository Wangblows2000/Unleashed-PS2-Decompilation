/*
 * func_00224210 -- SLUS_218.46, 0x00224210, 112 bytes. Names are placeholders; original source file unknown.
 * Copies a 12-byte vector (*pos) to the stack, allocates 12 bytes with func_00116E70(self, 12), copies the
 * vector into it with func_0067EB10 (memcpy-like), then calls func_00117E60(self, func_00224280, arg + 1).
 * Register-proven: self=$a0, pos=$a2, arg=$a3; $a1 not read. TENTATIVE: names, callback type.
 */
#include "common.h"
struct Vec3 { f32 x, y, z; };
extern "C" {
void* func_00116E70(void* self, s32 size);
void func_0067EB10(void* dst, const void* src, s32 size);
void func_00117E60(void* self, void (*cb)(void), s32 arg);
void func_00224280(void);
}
extern "C" void func_00224210(void* self, s32 unused, const Vec3* pos, s32 arg) {
    Vec3 v = *pos;
    func_0067EB10(func_00116E70(self, sizeof(Vec3)), &v, sizeof(Vec3));
    func_00117E60(self, func_00224280, arg + 1);
}
