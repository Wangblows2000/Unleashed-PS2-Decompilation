// near miss: 45/64, top==1 test is bne+nop with separate -1 block in original
#include "common.h"
extern "C" {
s32 func_00119AD0(void* v);
s32 func_0030A710(void** out, void* v, s32 i);
s32 func_00681890(void* a, void* b);
void func_00240C00(void* h, s32 a);
void func_00116D20(void* v, s32 b);
}
struct Obj {
    u8 on; char pad[3]; void* h; char pad2[0x40]; char name[4];
    bool Do(s32 a) {
        while (on) {
            if (h) { func_00240C00(h, a); return true; }
            break;
        }
        return false;
    }
    bool DoIf(void* p) {
        while (on) {
            if (p && func_00681890(p, name)) break;
            if (h) { func_00240C00(h, 1); return true; }
            break;
        }
        return false;
    }
};
extern "C" s32 func_0023F110(Obj* self, void* v) {
    s32 top = func_00119AD0(v);
    if (top == 2) {
        void* p;
        if (func_0030A710(&p, v, 2)) {
            func_00116D20(v, (u8)self->DoIf(p));
            return 1;
        }
        return -1;
    }
    if (top == 1) {
        func_00116D20(v, (u8)self->Do(1));
        return 1;
    }
    return -1;
}
