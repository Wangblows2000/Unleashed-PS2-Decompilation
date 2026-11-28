// Family template: lazily creates singleton A (ptr D_@A1@, object D_@A3@, ctor func_@A0@, dtor func_@A2@,
// guard D_@A4@, node D_@A5@) and singleton B (ptr D_@A7@, object D_@A9@, ctor func_@A6@, dtor func_@A8@,
// guard D_@A10@, node D_@A11@). If func_@A12@(A, 0) has any of the low 3 bits set and B exists with byte 0 set and
// a handle at +4, calls func_@A13@(handle, (@N1@<<16)|@N0@, 100, 0, 1, 1); if the low bits are clear calls
// func_@A14@((@N1@<<16)|@N0@, 0x10, 1, 0). Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct W20SnA_@SELF@ { u8 b; };
struct W20SnB_@SELF@ { u8 b0; u8 p[3]; void* h4; };
extern "C" W20SnA_@SELF@* D_@A1@;
extern "C" void func_@A0@(void* self);
extern "C" void func_@A2@(void* self, s32 flags);
extern "C" u8 D_@A3@[];
extern "C" s8 D_@A4@;
extern "C" u8 D_@A5@[];
extern "C" W20SnB_@SELF@* D_@A7@;
extern "C" void func_@A6@(void* self);
extern "C" void func_@A8@(void* self, s32 flags);
extern "C" u8 D_@A9@[];
extern "C" s8 D_@A10@;
extern "C" u8 D_@A11@[];
extern "C" s32 func_@A12@(void* s, s32 i);
extern "C" void func_@A13@(void* h, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void func_@A14@(s32 a, s32 b, s32 c, s32 d);
extern "C" void func_@SELF@() {
    if (!D_@A1@) {
        if (!D_@A4@) {
            func_@A0@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A2@, D_@A5@);
            D_@A4@ = 1;
        }
        D_@A1@ = (W20SnA_@SELF@*)D_@A3@;
    }
    if (func_@A12@(D_@A1@, 0) & 7) {
        if (!D_@A7@) {
            if (!D_@A10@) {
                func_@A6@(D_@A9@);
                __register_global_object(D_@A9@, (void*)func_@A8@, D_@A11@);
                D_@A10@ = 1;
            }
            D_@A7@ = (W20SnB_@SELF@*)D_@A9@;
        }
        W20SnB_@SELF@* b = D_@A7@;
        if (b && b->b0 && b->h4) func_@A13@(b->h4, ((@N1@ << 16) | @N0@), 100, 0, 1, 1);
    } else {
        func_@A14@(((@N1@ << 16) | @N0@), 0x10, 1, 0);
    }
}
