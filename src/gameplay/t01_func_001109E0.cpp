#include "common.h"
struct Obj_001109E0 { char pad[0x20]; int id; };
struct Self_001109E0 { char pad[0x78]; Obj_001109E0* arr[4]; Obj_001109E0*& at(int i) { return arr[i]; } };
extern "C" char D_0087F8F0[][0x40];
extern "C" Obj_001109E0* func_001F3440(void*, int, void*);
extern "C" Obj_001109E0* func_001109E0(Self_001109E0* self, int key) {
    int n = 4;
    int fr = n;
    for (int i = 0; i < 4; i++) {
        Obj_001109E0* o = self->arr[i];
        if (!o) {
            if (fr == n) fr = i;
        } else if (key == o->id) {
            return o;
        }
    }
    if (fr != 4) {
        int j = fr << 2;
        Obj_001109E0*& r = *(Obj_001109E0**)(j + (int)self + 0x78);
        r = func_001F3440(self, key, D_0087F8F0[fr]);
        return r;
    }
    return 0;
}
