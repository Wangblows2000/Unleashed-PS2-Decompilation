/*
 * func_00522F20 -- SLUS_218.46, 0x00522F20, 308 bytes. Names are placeholders.
 * Calls func_00522E50(a1, desc->0x10, desc->0xC) for desc = self->4, then (unless all bits 0x1C000 of the
 * state word D_0089C934 are set) merges mode bits from desc->0 into that word, and when the result differs
 * from the cached value D_0089C954 it stores it and passes the entry selected through the pointer tables
 * D_0076AF30 / D_0076A2B0 to func_00536110. Finishes with func_005371F0() and
 * func_00537220(desc->8, desc->4, 1).
 * TENTATIVE: types and meaning of the fields.
 */
#include "common.h"

struct Desc_00522F20 {
    u32 mode;    /* 0x00 */
    s32 a;       /* 0x04 */
    s32 b;       /* 0x08 */
    s32 c;       /* 0x0C */
    s32 d;       /* 0x10 */
};

struct Obj_00522F20 {
    char pad00[4];
    Desc_00522F20* desc; /* 0x04 */
};

extern "C" u32 D_0089C900[];
extern "C" u32 D_0089C934[];
extern "C" u32 D_0089C940[];
extern "C" u32 D_0089C954[];
extern "C" void** D_0076AF30[];
extern "C" void** D_0076A2B0[];
extern "C" void func_00522E50(void* p, s32 d, s32 c);
extern "C" void func_00536110(void* e);
extern "C" void func_005371F0(void);
extern "C" void func_00537220(s32 b, s32 a, s32 one);

extern "C" void func_00522F20(Obj_00522F20* self, void* p) {
    Desc_00522F20* desc = self->desc;
    u32 mode;
    u32 v;
    void** tbl;
    mode = desc->mode;
    func_00522E50(p, desc->d, desc->c);
    v = D_0089C934[0];
    if ((v & 0x1C000) != 0x1C000) {
        if (D_0089C900[0] != 0 && D_0089C940[0] != 0) {
            D_0089C934[0] = v | 0x2000;
        }
        v = D_0089C934[0];
        v |= (mode & 0x70) << 1;
        v |= (mode & 3) << 11;
        if (D_0089C954[0] != v) {
            D_0089C954[0] = v;
            if (v & 0x80000000) {
                tbl = D_0076AF30[(v & 0x3FF00) >> 8];
            } else {
                tbl = D_0076A2B0[v >> 8];
            }
            func_00536110(tbl[v & 0x7F]);
        }
    }
    func_005371F0();
    func_00537220(desc->b, *(volatile s32*)&desc->a, 1);
}
