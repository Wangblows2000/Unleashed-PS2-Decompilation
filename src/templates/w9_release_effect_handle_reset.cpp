// Family template (TENTATIVE): if the handle at this+@N0@ is not negative: func_@A0@(cached_static(), handle);
// handle = -1; this->unk@N1@ = -1.0f; set bit 0 of the halfword +4;
// then always this->unk@N2@ = 0. cached_static() is the inlined accessor of w4_cached_static_getter (pointer cache
// D_@A2@, object D_@A3@ built by func_@A4@, guard D_@A5@, __register_global_object(obj, func_@A7@, D_@A8@)).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_@A4@(void* obj);
extern "C" void func_@A7@(void* obj, s32 flags);
extern "C" void func_@A0@(void* mgr, s32 handle);
extern void* D_@A2@;
extern u8 D_@A3@[];
extern s8 D_@A5@;
extern u8 D_@A8@[];
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) >= 0) {
        if (!D_@A2@) {
            if (!D_@A5@) {
                func_@A4@(D_@A3@);
                __register_global_object(D_@A3@, (void*)func_@A7@, D_@A8@);
                D_@A5@ = 1;
            }
            D_@A2@ = D_@A3@;
        }
        func_@A0@(D_@A2@, *(s32*)(self + @N0@));
        *(s32*)(self + @N0@) = -1;
        *(f32*)(self + @N1@) = -1.0f;
        *(u16*)(self + 4) |= 1;
    }
    *(u32*)(self + @N2@) = 0;
}
