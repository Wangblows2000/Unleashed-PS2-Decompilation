#include "common.h"
struct T { char pad[0x20]; s32 key; };
struct D { char pad[0x40]; };
extern D D_0087F9F0[];
struct Obj {
    char pad[0x88];
    T* arr[3];
    char pad2[0x998 - 0x94];
    s32 f998; s32 f99C; s32 f9A0; s32 f9A4; s32 f9A8;
};
extern "C" T* func_001F3440(Obj* o, s32 key, D* d);
extern "C" void func_00110E50(Obj* o, s32 key, s32 arg) {
    T** pp;
    T* p;
    s32 slot = 3;
    for (s32 i = 0; i < 3; i++) {
        T* q = o->arr[i];
        if (!q) {
            if (slot == 3) slot = i;
        } else if (key == q->key) {
            p = q;
            goto found;
        }
    }
    if (slot != 3) {
        int j = slot << 2;
        pp = (T**)(j + (int)o + 0x88);
        *pp = func_001F3440(o, key, &D_0087F9F0[slot + 4]);
        p = *pp;
    } else p = 0;
found:
    if (p) {
        o->f998 = 1;
        o->f99C = key;
        o->f9A0 = 0;
        o->f9A4 = arg;
        o->f9A8 = 0;
    }
}
