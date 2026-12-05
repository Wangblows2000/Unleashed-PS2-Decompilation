/*
 * func_00529FC0 -- SLUS_218.46, 0x00529FC0, 1164 bytes. Names are placeholders.
 * Picks a scale and a header size from flag bits of self->flags, then walks the word stream at self->data:
 * for each block it seeds func_00680470, fills four colour bytes at 0x008728C8 from func_00680488 results and
 * the float at 0x00873E94, calls func_00536D80/func_00536DC0 on a local and advances by func_00537220 blocks.
 * TENTATIVE: all field meanings.
 */
#include "common.h"
struct S12nObj00529FC0 {
    u32 flags;
    s32 count;
    u32* data;
};
struct S12nLocal00529FC0 {
    u8 b[0x30];
};
struct S12nRgba00529FC0 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};
extern "C" S12nRgba00529FC0 D_008728C8;
extern "C" f32 D_00873E94;
extern "C" s32 D_0089C884[];
extern "C" void func_005371F0();
extern "C" void func_00680470(s32 seed);
extern "C" s32 func_00680488();
extern "C" void func_00536D80(S12nLocal00529FC0* l, s32 a, s32 b, s32 c, u8 r, u8 g, u8 bl, u8 al);
extern "C" void func_00536DC0(S12nLocal00529FC0* l);
extern "C" void func_00537220(u32* p, u32 n, s32 c);

extern "C" void func_00529FC0(S12nObj00529FC0* self) {
    u32* p = self->data;
    f32 scale = 0.0f;
    u32 flags = self->flags;
    s32 idx = 4;
    u32 hdr;
    switch (flags & 0xC) {
    case 4:
        switch (flags & 3) {
        case 1:
            scale = 8.0f;
            if (p[1] == 0) {
                hdr = 0x16;
            } else {
                idx = 2;
                hdr = 0xF;
            }
            break;
        case 2:
            scale = 6.0f;
            if (p[1] == 0) {
                hdr = 0x18;
            } else {
                idx = 2;
                hdr = 0xF;
            }
            break;
        }
        if (flags & 0x100) {
            scale += 2.0f;
        }
        break;
    case 8:
        switch (flags & 3) {
        case 1:
            scale = 5.5f;
            if (p[1] == 0) {
                hdr = 0x16;
            } else {
                idx = 2;
                hdr = 0xF;
            }
            break;
        case 2:
            scale = 5.0f;
            if (p[1] == 0) {
                hdr = 0x18;
            } else {
                idx = 2;
                hdr = 0xF;
            }
            break;
        }
        if (flags & 0x100) {
            scale += 1.0f;
        }
        break;
    default:
        switch (flags & 0x70) {
        case 0x20:
            scale = 16.0f;
            if (flags & 0x100) {
                scale += 4.0f;
            }
            break;
        case 0x10:
            if (flags & 0x100) {
                scale = 4.0f;
            }
        default:
            scale += 12.0f;
            break;
        }
        hdr = 0x10;
        break;
    }

    func_005371F0();
    s32 off = idx << 2;
    s32 done = 0;
    s32 i = 0;
    do {
        s32 len = *(s32*)((s32)p + off);
        s32 seed = (i + D_0089C884[0] * 10000) * 7;
        i++;
        func_00680470(seed);
        D_008728C8.r = (u8)(255.0f * (4.6566128730773926e-10f * (f32)func_00680488()));
        D_008728C8.g = (u8)(255.0f * (4.6566128730773926e-10f * (f32)func_00680488()));
        D_008728C8.b = (u8)(255.0f * (4.6566128730773926e-10f * (f32)func_00680488()));
        D_008728C8.a = (u8)(128.0f * D_00873E94);
        S12nLocal00529FC0 l;
        func_00536D80(&l, 0, 1, 4, D_008728C8.r, D_008728C8.g, D_008728C8.b, D_008728C8.a);
        func_00536DC0(&l);
        u32 n = ((hdr + (u32)(0.5f + (f32)len * scale)) + 3 & ~3) >> 2;
        func_00537220(p, n, 1);
        done += n;
        p += n * 4;
    } while (done < self->count - 1);
}
