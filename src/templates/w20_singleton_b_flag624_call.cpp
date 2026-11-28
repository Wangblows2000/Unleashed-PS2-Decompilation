// Family template: if (self->word@N2@ == 0) { lazily create singleton B (ptr D_@A1@, object D_@A3@, ctor func_@A0@,
// dtor func_@A2@, guard D_@A4@, node D_@A5@); if (B && B->b0 && B->h4) func_@A6@(B->h4, C, 100, 0, 1, 0); }
// else func_@A7@(C, 0, 0, 0) with C = (@N1@ << 16) | @N0@. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct W20SnB_@SELF@ { u8 b0; u8 p[3]; void* h4; };
extern "C" W20SnB_@SELF@* D_@A1@;
extern "C" void func_@A0@(void* self);
extern "C" void func_@A2@(void* self, s32 flags);
extern "C" u8 D_@A3@[];
extern "C" s8 D_@A4@;
extern "C" u8 D_@A5@[];
extern "C" void func_@A6@(void* h, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void func_@A7@(s32 a, s32 b, s32 c, s32 d);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N2@) == 0) {
        if (!D_@A1@) {
            if (!D_@A4@) {
                func_@A0@(D_@A3@);
                __register_global_object(D_@A3@, (void*)func_@A2@, D_@A5@);
                D_@A4@ = 1;
            }
            D_@A1@ = (W20SnB_@SELF@*)D_@A3@;
        }
        W20SnB_@SELF@* b = D_@A1@;
        if (b && b->b0 && b->h4) func_@A6@(b->h4, ((@N1@ << 16) | @N0@), 100, 0, 1, 0);
    } else {
        func_@A7@(((@N1@ << 16) | @N0@), 0, 0, 0);
    }
}
