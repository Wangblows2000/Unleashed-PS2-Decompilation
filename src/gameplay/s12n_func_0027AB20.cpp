/*
 * func_0027AB20 -- SLUS_218.46, 0x0027AB20, 1168 bytes. Names are placeholders.
 * Debug page drawer ("CSD VIERER / ONE SELECT", "... / GNCP SELECT", "... / KEY SELECT" at 0x007CAD60,
 * 0x007CAD90, 0x007CADB0): by self+0x80 lists up to 10 strings (const row counts at 0x007CAD40/48/50) with
 * func_005332D0, draws a ">" cursor clamped with max/min, then updates shared objects.
 * TENTATIVE: all field meanings.
 */
#include "common.h"
struct S12nStr0027AB20 {
    u32 w0;
    u32 w4;
    char* p8;
};
struct S12nItem0027AB20 {
    S12nStr0027AB20 name;
    u32 pad0C;
    s32 hasRef;
    S12nStr0027AB20* table;
    u8 flag;
    u8 pad19[3];
    s32 index;
};
class S12nSub0027AB20 {
public:
    char pad[0x10];
    virtual void v0();
    virtual void v1();
};
struct S12nObj0027AB20 {
    u32 pad0;
    S12nSub0027AB20 sub;
    u8 pad18[0x28 - 0x18];
    u8 obj28[0x48 - 0x28];
    u32 count1;
    S12nStr0027AB20* items1;
    s32 sel1;
    u32 top1;
    u32 pad58;
    u32 count2;
    S12nStr0027AB20* items2;
    s32 sel2;
    u32 top2;
    u32 pad6C;
    u32 count3;
    S12nItem0027AB20* items3;
    s32 sel3;
    u32 top3;
    s32 mode;
};
extern "C" const s32 D_007CAD40;
extern "C" const s32 D_007CAD48;
extern "C" const s32 D_007CAD50;
extern "C" char D_007CAD60[];
extern "C" char D_007CAD78[];
extern "C" char D_007CAD80[];
extern "C" char D_007CAD90[];
extern "C" char D_007CADB0[];
extern "C" char D_007CADC8[];
extern "C" char D_007CADD0[];
extern "C" f32 D_00870064;
extern "C" f32 D_008709B0;
extern "C" s32 D_008713C0;
extern "C" s32 D_008713C4;
extern "C" s32 D_008713C8;
extern "C" s8 D_00872C54;
extern "C" void* D_00872C64;
extern "C" u8 D_008771D0[];
extern "C" u8 D_008812A0[];
extern "C" void func_00533280(u32 color);
extern "C" void func_005332D0(s32 x, s32 y, const char* fmt, ...);
extern "C" void func_000D2F60(void* p);
extern "C" void func_000D2F90(void* p);
extern "C" void func_00539F80(void* p, void (*dtor)(void*), void* chain);
extern "C" void func_000D3120(void* p, s32 v);
extern "C" void func_00218440(void* p, f32 v);
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
extern "C" f32 func_0067B168();
extern "C" void func_000DED30();

static inline const char* CStr(S12nStr0027AB20* s) {
    return (s->w0 & 1) ? s->p8 : (char*)s + 1;
}
template <class T> static inline const T& Max(const T& a, const T& b) {
    return (a < b) ? b : a;
}
template <class T> static inline const T& Min(const T& a, const T& b) {
    return (b < a) ? b : a;
}

extern "C" void func_0027AB20(S12nObj0027AB20* self) {
    if (self->mode == 1) {
        func_00533280(0xFFFF00FF);
        func_005332D0(3, 4, D_007CAD60);
        for (s32 i = 0; i < D_007CAD40; i++) {
            u32 idx = self->top1 + i;
            if (idx >= self->count1) {
                break;
            }
            func_005332D0(4, i + 6, D_007CAD78, CStr(&self->items1[idx]));
        }
        s32 d = self->sel1 - self->top1;
        d = Min(Max(d, D_008713C0), D_007CAD40 - 1);
        func_005332D0(3, d + 6, D_007CAD80);
    }
    if (self->mode == 2) {
        func_00533280(0xFFFF00FF);
        func_005332D0(3, 4, D_007CAD90);
        for (s32 i = 0; i < D_007CAD48; i++) {
            u32 idx = self->top2 + i;
            if (idx >= self->count2) {
                break;
            }
            func_005332D0(4, i + 6, D_007CAD78, CStr(&self->items2[idx]));
        }
        s32 d = self->sel2 - self->top2;
        d = Min(Max(d, D_008713C4), D_007CAD48 - 1);
        func_005332D0(3, d + 6, D_007CAD80);
    }
    if (self->mode == 3) {
        func_00533280(0xFFFF00FF);
        func_005332D0(3, 4, D_007CADB0);
        for (s32 i = 0; i < D_007CAD50; i++) {
            u32 idx = self->top3 + i;
            S12nItem0027AB20* it = &self->items3[i];
            if (idx >= self->count3) {
                break;
            }
            func_00533280(it->flag ? 0xFF0000FF : 0xFFFF00FF);
            func_005332D0(4, i + 6, D_007CADD0, CStr(&it->name),
                          it->hasRef == 0 ? D_007CADC8 : CStr(&it->table[it->index]));
        }
        func_00533280(0xFFFF00FF);
        s32 d = self->sel3 - self->top3;
        d = Min(Max(d, D_008713C8), D_007CAD50 - 1);
        func_005332D0(3, d + 6, D_007CAD80);
        func_00533280(0xFFFF00FF);
    }
    if (D_00872C64 == 0) {
        if (D_00872C54 == 0) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_008812A0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    func_00218440(self->obj28, D_008709B0);
    func_002184A0(self->obj28, 1.17549435e-38f, D_00870064, func_0067B168());
    self->sub.v1();
    func_000DED30();
}
