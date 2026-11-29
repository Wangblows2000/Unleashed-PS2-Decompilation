#include "common.h"
struct T { char pad[0x20]; s32 key; };
struct D { char pad[0x40]; };
extern D D_0087F8F0[];
struct Obj {
    char pad[0x78];
    T* arr[4];
    char pad2[0x984 - 0x88];
    s32 f984; s32 f988; s32 f98C; s32 f990; s32 f994;
};
extern "C" T* func_001F3440(Obj* o, s32 key, D* d);
extern "C" void func_00110FE0(Obj* o, s32 key);
extern "C" void func_00110D50(Obj* o, s32 key, s32 arg) {
    T** pp;
    T* p;
    s32 slot = 4;
    for (s32 i = 0; i < 4; i++) {
        T* q = o->arr[i];
        if (!q) {
            if (slot == 4) slot = i;
        } else if (key == q->key) {
            p = q;
            goto found;
        }
    }
    if (slot != 4) {
        int j = slot << 2;
        pp = (T**)(j + (int)o + 0x78);
        *pp = func_001F3440(o, key, &D_0087F8F0[slot]);
        p = *pp;
    } else p = 0;
found:
    if (p) {
        o->f984 = 1;
        o->f988 = key;
        o->f98C = 0;
        o->f990 = arg;
        o->f994 = 0;
        func_00110FE0(o, key);
    }
}
