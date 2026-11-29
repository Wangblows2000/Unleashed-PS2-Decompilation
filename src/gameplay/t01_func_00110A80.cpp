#include "common.h"
struct Obj_00110A80 { char pad[0x20]; int id; };
struct Self_00110A80 { char pad[0x88]; Obj_00110A80* arr[3]; Obj_00110A80*& at(int i) { return arr[i]; } };
extern "C" char D_0087F9F0[][0x40];
extern "C" Obj_00110A80* func_001F3440(void*, int, void*);
extern "C" Obj_00110A80* func_00110A80(Self_00110A80* self, int key) {
    int n = 3;
    int fr = n;
    for (int i = 0; i < 3; i++) {
        Obj_00110A80* o = self->arr[i];
        if (!o) {
            if (fr == n) fr = i;
        } else if (key == o->id) {
            return o;
        }
    }
    if (fr != 3) {
        int j = fr << 2;
        Obj_00110A80*& r = *(Obj_00110A80**)(j + (int)self + 0x88);
        r = func_001F3440(self, key, D_0087F9F0[fr + 4]);
        return r;
    }
    return 0;
}
