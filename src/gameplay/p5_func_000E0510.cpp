#include "common.h"
struct It {
    s32* p;
    It(s32* q) : p(q) {}
    s32& operator*() { return *p; }
    void operator++(int) { p++; }
};
struct Ent {
    s32 kind;
    char* data;
};
struct Obj {
    char pad0[0x48];
    Ent** tab;
    char pad4c[0x4];
    s32 n;
    s32* begin;
    s32 Collect(s32* q, s32 max) {
        s32 cnt = 0;
        It it(begin);
        s32 k = n;
        while (k > 0) {
            if (cnt >= max) return cnt;
            k--;
            cnt++;
            *q = *it;
            it++;
            q++;
        }
        return cnt;
    }
};
struct Self {
    char pad0[0x74];
    f32 x, y, z;
    char pad80[0xA00 - 0x80];
    Obj* obj;
};
extern "C" s32 func_000E0510(Self* self, f32* out) {
    s32 arr[24];
    if (self->obj) {
        s32 cnt = self->obj->Collect(arr, 24);
        for (s32 i = 0; i < cnt; i++) {
            Ent* e = self->obj->tab[arr[i]];
            if (e->kind == 1) {
                char* d = e->data;
                out[0] = *(f32*)(d + 0x18);
                out[1] = *(f32*)(d + 0x1C);
                out[2] = *(f32*)(d + 0x20);
                return 1;
            }
        }
    }
    out[0] = self->x;
    out[1] = self->y;
    out[2] = self->z;
    return 1;
}
