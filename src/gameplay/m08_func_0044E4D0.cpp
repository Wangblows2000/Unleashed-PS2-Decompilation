#include "common.h"
extern "C" void func_000D71D0(void* v, s32* pos, s32 n, const s32* val);
struct Vec {
    s32 cap; u32 size; s32* data;
    void push(const s32& v) { func_000D71D0(this, data + size, 1, &v); }
};
struct P { char pad[0x118]; Vec v; u8 b124; };
struct Self { char pad[4]; P* p; };
struct E { u16 a; u16 b; };
extern "C" u8 D_00873704;
extern "C" u8 D_00873708;
extern "C" u32 D_00872184;
extern "C" u32 D_00872188;
extern "C" void* D_00872F48;
extern "C" u8 D_00873714;
extern "C" u8 D_00872180;
extern "C" s32 D_00873710;
extern "C" u32 D_0087217C;
extern "C" s32 func_0044E800(Self* s);
extern "C" s32 func_001EE080(void* m);
extern "C" E* func_001EE090(void* m, u32 i);
extern "C" void func_001EE0A0(void* m, s32 i, s32 z);
extern "C" void func_0044E4D0(Self* self) {
    if (func_0044E800(self)) {
        if (D_00873704) {
            for (u32 i = 0; i < D_00872184; i++) { P* p = self->p; p->v.push(-(s32)(i + 1)); }
        }
        if (D_00873708) {
            for (u32 i = 0; i < D_00872188; i++) {
                P* p = self->p;
                s32 tab[12] = {0x0, 0x60, 0x90, 0xb4, 0xd8, 0xf4, 0x105, 0x10b, 0x111, 0x117, 0x11d, 0x123};
                p->v.push(i + tab[0]);
            }
        }
        return;
    }
    if (func_001EE080(D_00872F48) > 0) {
        P* p = self->p;
        u32 n = func_001EE080(D_00872F48);
        for (u32 i = 0; i < n; i++) {
            E* e = func_001EE090(D_00872F48, i);
            s32 b = e->b;
            s32 a = e->a;
            s32 tab[12] = {0x0, 0x60, 0x90, 0xb4, 0xd8, 0xf4, 0x105, 0x10b, 0x111, 0x117, 0x11d, 0x123};
            if (a < 0) p->v.push(-b);
            else if (a < 12) p->v.push(b + tab[a]);
        }
    } else if (D_00873714) {
        P* p = self->p;
        for (s32 i = 0; i < D_0087217C; i++) {
            if (D_00872180) func_001EE0A0(D_00872F48, i, 0);
            s32 t = D_00873710;
            s32 tab[12] = {0x0, 0x60, 0x90, 0xb4, 0xd8, 0xf4, 0x105, 0x10b, 0x111, 0x117, 0x11d, 0x123};
            if (i < 0) p->v.push(-t);
            else if (i < 12) p->v.push(t + tab[i]);
        }
    } else {
        self->p->b124 = 1;
    }
}
