// near miss: 18/66, bool-flag branch layout and return block placement differ
/*
 * func_0023EC00 -- SLUS_218.46, 0x0023EC00, 264 bytes. Names are placeholders.
 * Dispatches on func_00119AD0(arg) (2 or 1) and reports a flag computed from self to func_00116D20.
 */
#include "common.h"
struct T_0023EC00 {
    char pad0[0x70];
    u32 flags;
};
struct S_0023EC00 {
    u8 on;
    char pad1[3];
    T_0023EC00* obj;
    char pad8[0x40];
    char x48[4];
};
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 func_0030A710(void** out, void* a);
extern "C" s32 func_00681890(void* v, void* key);
extern "C" void func_00116D20(void* a, bool b);
static inline bool live(S_0023EC00* self) {
    T_0023EC00* o = self->obj;
    if (o) {
        return (o->flags & 0x80000000) != 0;
    }
    return false;
}
extern "C" s32 func_0023EC00(S_0023EC00* self, void* a) {
    s32 t = func_00119AD0(a);
    if (t == 2) {
        void* v;
        if (!func_0030A710(&v, a)) return -1;
        bool b;
        if (self->on) {
            if (v && func_00681890(v, self->x48)) {
                b = false;
            } else {
                b = live(self);
            }
        } else {
            b = false;
        }
        func_00116D20(a, b);
        return 1;
    }
    if (t == 1) {
        func_00116D20(a, self->on ? live(self) : false);
        return 1;
    }
    return -1;
}
