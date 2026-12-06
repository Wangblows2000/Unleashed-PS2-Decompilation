/*
 * func_009876E0 -- PS2ROOT/BIN/DRAGOON.BIN, runtime 0x009876E0, 76 bytes (boss overlay, gameplay).
 * Factory: allocates 0xE90 bytes with main-executable func_000D6BD0 and, if that succeeded, constructs the
 * object with clsBossEggDragoonGatling_Construct_DRAGOON(obj, this, float). The float survives the call in callee-saved $f20.
 * This is probably `new T(owner, f)` with a class-specific allocator; written as explicit calls because the
 * class and the allocator's real name are unknown (TENTATIVE).
 * Register-proven: owner in $a0, float in $f12, no return value. Types TENTATIVE.
 */
#include "common.h"
extern "C" void* func_000D6BD0(u32 size);
extern "C" void clsBossEggDragoonGatling_Construct_DRAGOON(void* obj, void* owner, f32 arg);
extern "C" void func_009876E0(void* self, f32 arg) {
    void* p = func_000D6BD0(0xE90);
    if (p != 0) {
        clsBossEggDragoonGatling_Construct_DRAGOON(p, self, arg);
    }
}
