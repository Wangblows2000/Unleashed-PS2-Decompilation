// near miss: 13/71, ctor needs no-null-check placement; subobject address unfolded, alloc shape
#include "common.h"
extern "C" u8 D_0084B8E0[];
extern "C" u8 D_0084A2C0[];
extern "C" s32 D_00872F94;
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
extern "C" void* func_000D6BD0(u32 n);
struct Vec3 {
    f32 x, y, z;
    void* vt;
};
struct CC_00166ED0 {
    char pad[0x28];
    CC_00166ED0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_00166ED0* func_00166ED0(CC_00166ED0*);
extern "C" void func_0016DA50(void*, CC_00166ED0*);
extern "C" void func_000E9D30(void*, CC_00166ED0*, CC_00166ED0*);
struct SP {
    CC_00166ED0* px;
    void* pn;
};
struct Sub {
    char pad0[0x10];
    Vec3 v;
    char pad20[0x40];
};
struct CPlayerContext {
    void* vt;
    char pad4[0xC];
    Sub a;
    Sub b;
    s32 mD0;
    u8 mD4;
    u8 mD5;
    u8 mD6;
    s32 mD8;
    s32 mDC;
    s32 mE0;
    char padE4[0xC];
    Vec3 vF0;
    u8 m100;
    u8 m101;
    s32 m104;
    u8 m108;
    u8 m109;
    u8 m10A;
    s32 m10C;
    s32 m110;
    SP sp;
};
static inline Vec3* initV(Vec3* v) {
    v->vt = D_0084A2C0;
    func_001F94C0(v);
    return v;
}
static inline Sub* initSub(Sub* s) { initV(&s->v); return s; }
extern "C" CPlayerContext* CPlayerContext_Construct(CPlayerContext* self, s32 arg) {
    self->vt = D_0084B8E0;
    initSub(&self->a);
    initSub(&self->b);
    self->mD4 = 1;
    self->mD0 = arg;
    self->mD5 = 1;
    self->mD6 = 1;
    self->mD8 = 0;
    self->mDC = 0;
    self->mE0 = D_00872F94;
    self->vF0.vt = D_0084A2C0;
    func_001F9760(&self->vF0, D_007C2DD0);
    self->m101 = 0;
    self->m108 = 0;
    self->m104 = -1;
    self->m109 = 1;
    self->m10A = 0;
    self->m10C = 0;
    CC_00166ED0* p = (CC_00166ED0*)func_000D6BD0(0x28);
    self->m110 = 0;
    if (p) p = func_00166ED0(p);
    SP* sp = &self->sp;
    sp->px = p;
    func_0016DA50(&sp->pn, p);
    func_000E9D30(&sp->pn, p, p);
    return self;
}
/* CPlayerContext_Construct was func_0016D880 (address 0x0016D880); evidence: analysis/naming/names.csv */
