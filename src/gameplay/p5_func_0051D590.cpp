/*
 * func_0051D590 -- SLUS_218.46, 0x0051D590, 320 bytes. Names are placeholders.
 * If bit 0 of the control word is set, asks func_00518EE0 whether time t is handled; if not, falls back
 * to func_0051CF00(out, obj). Otherwise stores obj in D_00873C50 and, for each of obj->count records
 * (0x90 bytes each at obj->recs), evaluates func_0051D070 and writes position, rotation and scale into
 * consecutive 0x30-byte output entries.
 * TENTATIVE: types and meaning of the fields.
 */
#include "common.h"

struct Out_0051D590 {
    f32 p[3];    /* 0x00 */
    f32 pad0C;
    f32 q[4];    /* 0x10 */
    f32 s[3];    /* 0x20 */
    f32 pad2C;
};

struct Obj_0051D590 {
    char pad00[0x28];
    s32 count;   /* 0x28 */
    char pad2C[4];
    char* recs;  /* 0x30, 0x90 bytes each */
};

struct Ctl_0051D590 {
    u32 flags;   /* 0x00 */
    f32 a;       /* 0x04 */
    f32 b;       /* 0x08 */
};

extern "C" Obj_0051D590* D_00873C50;
extern "C" s32 func_00518EE0(f32* t, u32 flags, f32 a, f32 b, f32 c);
extern "C" void func_0051CF00(Out_0051D590* out, Obj_0051D590* obj);
extern "C" s32 func_0051D070(s32* a, s32* b, s32* c, f32* p, f32* s, f32* q, s32 z, void* rec, f32 t,
                             s32 i, Ctl_0051D590* ctl, s32 prev);

extern "C" void func_0051D590(Out_0051D590* out, Obj_0051D590* obj, Ctl_0051D590* ctl, f32 t) {
    s32 a;
    s32 b;
    s32 c;
    f32 p[3];
    f32 s[3];
    f32 q[4];
    s32 i;
    s32 prev;
    if (ctl->flags & 1) {
        if (!func_00518EE0(&t, ctl->flags, ctl->a, ctl->b, t)) {
            func_0051CF00(out, obj);
            return;
        }
        D_00873C50 = obj;
        prev = 0;
        for (i = 0; i < obj->count; i++) {
            prev = func_0051D070(&a, &b, &c, p, s, q, 0, obj->recs + i * 0x90, t, i, ctl, prev);
            out->p[0] = p[0];
            out->p[1] = p[1];
            out->p[2] = p[2];
            out->q[0] = q[0];
            out->q[1] = q[1];
            out->q[2] = q[2];
            out->q[3] = q[3];
            out->s[0] = s[0];
            out->s[1] = s[1];
            out->s[2] = s[2];
            out++;
        }
    }
}
