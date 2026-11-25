// Family template: this->unk@N1@ = func_@A0@(cached_static(), @N0@, this + @N2@, 0, 0), where cached_static() is
// the inlined accessor of w4_cached_static_getter (pointer cache D_@A2@, object D_@A3@ built by func_@A4@, guard
// D_@A5@, registered with __register_global_object(obj, dtor func_@A7@, node D_@A8@)). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_@A4@(void* obj);
extern "C" void func_@A7@(void* obj, s32 flags);
extern "C" u32 func_@A0@(void* mgr, s32 id, void* pos, s32 a, s32 b);
extern void* D_@A2@;
extern u8 D_@A3@[];
extern s8 D_@A5@;
extern u8 D_@A8@[];
extern "C" void func_@SELF@(u8* self) {
    if (!D_@A2@) {
        if (!D_@A5@) {
            func_@A4@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A7@, D_@A8@);
            D_@A5@ = 1;
        }
        D_@A2@ = D_@A3@;
    }
    *(u32*)(self + @N1@) = func_@A0@(D_@A2@, @N0@, self + @N2@, 0, 0);
}
