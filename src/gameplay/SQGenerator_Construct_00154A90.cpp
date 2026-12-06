#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { u32 flags; union { f32 f; R* p; } u; };
struct H {
    u32 flags; R* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
extern "C" u8 D_0084B1E0[];
extern "C" u8 D_0084B0A0[];
extern "C" u8 D_0084B170[];
extern E D_00872DC0;
extern "C" void func_00149E70(void*, void*);
struct Obj {
    void* vt;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    u8* w14;
    E m18;
    s32 w20, w24, w28, w2C, w30, w34;
    char pad38[0x48 - 0x38];
    E m48;
    char pad50[0x68 - 0x50];
    s16 h68, h6A;
    s32 w6C, w70, w74, w78;
};
extern "C" Obj* SQGenerator_Construct(Obj* p, u8* parent, R* obj) {
    p->vt = D_0084B1E0;
    p->w4 = 0;
    p->w8 = 0;
    p->vt = D_0084B0A0;
    p->vt = D_0084B170;
    p->m18.flags = 0x1000001;
    p->m18.u.p = 0;
    p->w20 = 0;
    p->w24 = 0;
    p->w28 = 0;
    p->w2C = 0;
    p->w30 = 0;
    p->w34 = 0;
    p->h68 = 0;
    p->h6A = 0;
    p->m48.flags = 0x1000001;
    p->w6C = 0;
    p->w70 = 0;
    p->w74 = 0;
    {
        H t;
        t.p = obj;
        t.flags = 0x8000100;
        if (t.flags & 0x8000000) obj->rc++;
        f32 of = p->m18.u.f;
        int old = p->m18.flags;
        f32 nf = *(f32*)&t.p;
        p->m18.u.f = nf;
        int nfl = t.flags;
        p->m18.flags = nfl;
        if (nfl & 0x8000000) p->m18.u.p->rc++;
        if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
    }
    p->w78 = 0;
    p->m48 = D_00872DC0;
    p->wC = 0;
    p->w10 = 0;
    p->w14 = parent;
    func_00149E70(parent + 0x3C, p);
    return p;
}
/* SQGenerator_Construct was func_00154A90 (address 0x00154A90); evidence: analysis/naming/names.csv */
