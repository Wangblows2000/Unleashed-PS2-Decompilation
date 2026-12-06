#include "common.h"
struct TEX0 {
    u64 tbp0 : 14;
    u64 tbw : 6;
    u64 psm : 6;
    u64 tw : 4;
    u64 th : 4;
    u64 tcc : 1;
    u64 tfx : 2;
    u64 cbp : 14;
    u64 cpsm : 4;
    u64 csm : 1;
    u64 csa : 5;
    u64 cld : 3;
};
struct Fmt { s32 psm; s32 bpp; s32 flags; };
struct Desc { char pad[8]; s32 fmt; s32 w; s32 h; char pad14[0xC]; u8 filt; char pad21[3]; u8 shared; char pad25[3]; s32 a28; };
struct Tex { char pad[8]; u16 flags; u16 zA; u16 w; u16 h; char pad10[8]; TEX0 tex0; char pad20[0x2C]; s32 x4C; };
struct Arr { char pad[4]; Tex* data; };
struct Mgr { char pad[8]; s32 base; };
struct Obj { char pad[0x38]; TEX0 tex0; void* buf; Arr* arr; s32 mem; s32 addr; char pad50[0xC]; s32 h5C; };
extern "C" char D_00872C60;
extern "C" Mgr* D_00873C08;
extern "C" char D_00877240[];
extern "C" char D_0087C290[];
extern "C" s32 func_00538760(s32 w, s32 h, s32 bpp, s32 a, s32 b);
extern "C" void CTextureSwap_Construct(void* p);
extern "C" void CTextureSwap_Destruct(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* n);
extern "C" s32 func_00509420(Mgr* m, s32 sz);
extern "C" s32 func_0051F1D0(s32 sz);
extern "C" void* func_0051ED40(s32 n);
extern "C" void* Heap_Alloc(void* p, s32 a, s32 b, s32 c);
extern "C" void func_0051ED60(Arr** a, s32 n, void* p);
extern "C" void func_005345B0(Tex* t, s32 addr, s32 a, s32 b, s32 c, s32 d);
extern "C" void func_00539240(Obj* o, s32 tw, s32 th, s32 psm, s32 tbp, s32 w, s32 h);
extern "C" void func_000E10B0(Obj* o, s32 a);
inline Mgr* getMgr() {
    if (D_00873C08 == 0) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, CTextureSwap_Destruct, D_0087C290);
            D_00872C60 = 1;
        }
        D_00873C08 = (Mgr*)D_00877240;
    }
    return D_00873C08;
}
extern "C" s32 func_000E0CC0(Obj* o, Desc* d) {
    Fmt tab[8] = { {0x14, 4, 0x6200}, {0x2C, 4, 0x6200}, {0x24, 4, 0x6200}, {0x13, 8, 0x6400},
                   {0x1B, 8, 0x6400}, {0x2, 0x10, 0x6008}, {0x1, 0x18, 0x600A}, {0x0, 0x20, 0x6009} };
    Fmt* f = &tab[d->fmt];
    s32 w = d->w;
    s32 h = d->h;
    s32 sz = func_00538760(w, h, f->bpp, 0, 0);
    if (d->shared) {
        Mgr* m = getMgr();
        o->h5C = func_00509420(m, sz);
        o->addr = m->base;
    } else {
        s32 r = func_0051F1D0(sz);
        o->mem = r;
        o->addr = r;
        if (!o->mem) return 0;
    }
    o->buf = Heap_Alloc(func_0051ED40(1), 0, 0, 0);
    func_0051ED60(&o->arr, 1, o->buf);
    Tex* t = o->arr->data;
    t->flags = f->flags;
    t->w = w;
    t->h = h;
    t->zA = 0;
    t->x4C = 0x200;
    func_005345B0(t, o->addr, 0, 0, d->filt, d->filt);
    TEX0 r = t->tex0;
    func_00539240(o, r.tw, r.th, r.psm, r.tbp0 << 8, t->w, t->h);
    o->tex0.cbp = t->tex0.cbp;
    o->tex0.cpsm = t->tex0.cpsm;
    o->tex0.csm = t->tex0.csm;
    o->tex0.csa = t->tex0.csa;
    o->tex0.cld = t->tex0.cld;
    func_000E10B0(o, d->a28);
    return 1;
}
