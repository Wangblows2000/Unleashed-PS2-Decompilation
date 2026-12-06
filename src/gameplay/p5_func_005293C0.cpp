#include "common.h"
extern "C" void func_005182E0(void* dst, void* src);
extern "C" void Matrix4_Multiply(void* dst, void* a, void* b);

struct Ent_005293C0 {
    u32 flags;
    s16 parent;
    char pad6[0x2A];
    char mtx[0x60];
};

struct Obj_005293C0 {
    char pad0[0x28];
    s32 count;
    char pad2C[4];
    Ent_005293C0* ents;
};

extern "C" void func_005293C0(char* out, Obj_005293C0* obj, char* local, void* root) {
    s32 i;
    for (i = 0; i < obj->count; i++) {
        Ent_005293C0* e = &obj->ents[i];
        if (e->parent != -1) {
            if (root) {
                Matrix4_Multiply(out + (e->parent << 6), root, local + (i << 6));
                if (!(e->flags & 8)) {
                    char* d = out + (e->parent << 6);
                    Matrix4_Multiply(d, d, e->mtx);
                }
            } else if (!(e->flags & 8)) {
                Matrix4_Multiply(out + (e->parent << 6), local + (i << 6), e->mtx);
            } else {
                func_005182E0(out + (e->parent << 6), local + (i << 6));
            }
        }
    }
}
