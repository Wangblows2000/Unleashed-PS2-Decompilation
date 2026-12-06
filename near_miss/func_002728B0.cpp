// near miss: 19/32, early a1->a2 copy and bool-or andi on both arms
#include "common.h"
struct A_002728B0 {
    char pad0[0x2C]; s32 m2C; char pad30[0x47 - 0x30]; u8 m47; char pad48[0x64 - 0x48]; f32 m64;
};
struct B_002728B0 { char pad0[0x37C]; u8 m37C; };
extern "C" void func_002676B0(A_002728B0* a, s32 b);
static inline bool Busy(A_002728B0* a) { bool r = a->m64 > 0.0f; if (!r) { s32 c = a->m47 == 1; r = c; } return r; }
extern "C" bool func_002728B0(A_002728B0* a, B_002728B0* b) {
    if (Busy(a)) return false;
    if (a->m2C) { if (b->m37C) { func_002676B0(a, 1); return true; } }
    return false;
}
