/* ASM FALLBACK: one trailing nop before the epilogue is not produced by the C attempts */
/*
 * func_00525A30 -- SLUS_218.46, 0x00525A30, 1168 bytes. Names are placeholders.
 * Writes a GIF-tag-like header (count | 1<<46 | prim<<47 | nreg<<60) and per-vertex words into the buffer
 * whose cursor is the word at 0x00873DD0, for 12-byte or 20-byte input vertices (selected by the word at
 * 0x00873DB0). Fixed-point coordinates use the scale/offset floats at 0x0089C7B0..0x0089C7BC.
 * TENTATIVE: all field meanings.
 */
#include "common.h"
struct S12nVa00525A30 {
    f32 x;
    f32 y;
    u32 rgba;
};
struct S12nVb00525A30 {
    f32 x;
    f32 y;
    u32 rgba;
    f32 s;
    f32 t;
};
union S12nW00525A30 {
    u32 u;
    f32 f;
};
struct S12nMat00525A30 {
    f32 v[8];
};
extern "C" u64 D_00873DB8;
extern "C" s32 D_00873CD0;
extern "C" s32 D_00873DB0;
extern "C" s32 D_00873DD0;
extern "C" s32 D_00873DD4;
struct S12nXf00525A30 {
    f32 ox;
    f32 sx;
    f32 oy;
    f32 sy;
};
extern "C" S12nXf00525A30 D_0089C7B0;
extern "C" void func_00536A40(S12nMat00525A30* m);

extern "C" void func_00525A30(s32 mode, void* verts, s32 n, f32 z) {
    u64 base = D_00873DB8;
    u32 zv;
    u64 prim;
    s32 i;
    if (z < 0.0f) {
        S12nMat00525A30 m;
        func_00536A40(&m);
        if (D_00873CD0 == 0) {
            z = 1.0f / z;
        }
        zv = (u32)(m.v[6] + -z * m.v[2]) << 4;
    } else {
        zv = ((u32)(255.0f * z) + 0xFFFF00) << 4;
    }
    switch (mode) {
    case 0:
        prim = base | 3;
        break;
    case 1:
        prim = base | 4;
        break;
    default:
        return;
    }
    if (D_00873DB0 == 1) {
        u64* tag = (u64*)D_00873DD0;
        tag[0] = (u64)(s64)n | (1ULL << 46) | (prim << 47) | (2ULL << 60);
        tag[1] = 0x41;
        D_00873DD4 = (s32)tag;
        D_00873DD0 = D_00873DD0 + 0x10;
        S12nVa00525A30* va = (S12nVa00525A30*)verts;
        i = 0;
        if (n > 0) do {
            u32 c = va->rgba;
            ((S12nW00525A30*)D_00873DD0)[0].u = c >> 24;
            ((S12nW00525A30*)D_00873DD0)[1].u = (c >> 16) & 0xFF;
            ((S12nW00525A30*)D_00873DD0)[2].u = (c >> 8) & 0xFF;
            ((S12nW00525A30*)D_00873DD0)[3].u = ((c & 0xFF) + 1) >> 1;
            ((S12nW00525A30*)D_00873DD0)[4].u = (u32)(D_0089C7B0.ox + va->x * D_0089C7B0.sx);
            ((S12nW00525A30*)D_00873DD0)[5].u = (u32)(D_0089C7B0.oy + va->y * D_0089C7B0.sy);
            ((S12nW00525A30*)D_00873DD0)[6].u = zv;
            ((S12nW00525A30*)D_00873DD0)[7].u = 0;
            D_00873DD0 = D_00873DD0 + 0x20;
            va++;
            i++;
        } while (i < n);
    } else {
        u64* tag = (u64*)D_00873DD0;
        tag[0] = (u64)(s64)n | (1ULL << 46) | (prim << 47) | (3ULL << 60);
        tag[1] = 0x412;
        D_00873DD4 = (s32)tag;
        D_00873DD0 = D_00873DD0 + 0x10;
        S12nVb00525A30* vb = (S12nVb00525A30*)verts;
        i = 0;
        if (n > 0) {
            do {
                u32 c = vb->rgba;
                ((S12nW00525A30*)D_00873DD0)[0].f = vb->s;
                ((S12nW00525A30*)D_00873DD0)[1].f = vb->t;
                ((S12nW00525A30*)D_00873DD0)[2].f = 1.0f;
                ((S12nW00525A30*)D_00873DD0)[4].u = ((c >> 24) + 1) >> 1;
                ((S12nW00525A30*)D_00873DD0)[5].u = (((c >> 16) & 0xFF) + 1) >> 1;
                ((S12nW00525A30*)D_00873DD0)[6].u = (((c >> 8) & 0xFF) + 1) >> 1;
                ((S12nW00525A30*)D_00873DD0)[7].u = ((c & 0xFF) + 1) >> 1;
                ((S12nW00525A30*)D_00873DD0)[8].u = (u32)(D_0089C7B0.ox + vb->x * D_0089C7B0.sx);
                ((S12nW00525A30*)D_00873DD0)[9].u = (u32)(D_0089C7B0.oy + vb->y * D_0089C7B0.sy);
                ((S12nW00525A30*)D_00873DD0)[10].u = zv;
                ((S12nW00525A30*)D_00873DD0)[11].u = 0;
                D_00873DD0 = D_00873DD0 + 0x30;
                vb++;
                i++;
            } while (i < n);
            asm volatile("nop");
        }
    }
}
