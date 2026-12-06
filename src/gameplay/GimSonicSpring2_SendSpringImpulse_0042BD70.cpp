#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class SpCounted {
public:
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { use++; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct Cnt {
    SpCounted* pi;
    Cnt(const Cnt& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~Cnt() { if (pi != 0) pi->release(); }
};
struct SpD { void* px; Cnt pn; };
struct SpE { void* px; Cnt pn; };
struct Sp {
    void* px; Cnt pn;
    Sp(const SpD& o) : px(o.px), pn(o.pn) {}
    Sp(const SpE& o) : px(o.px), pn(o.pn) {}
};
struct M44 { f32 m[16]; };
struct Self { char pad0[0x20]; char x20[0xA0]; char xC0[0xD8]; s32 x198; s32 x19C; char pad1A0[4]; f32 x1A4; f32 x1A8; f32 x1AC; s32 x1B0; s32 x1B4; s32 x1B8; char pad1BC[0xA4]; char x260[0x40]; };
extern void* D_00872F48;
extern "C" char D_007F8E60[];
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void func_001FA1B0(M44*, void*);
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_001F9CF0(void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" SpD func_003FE820(const CVector&, const CVector&, const f32&, const f32&, const bool&, const bool&, const bool&);
extern "C" SpE Message_MsgActionChain_MakeSharedPtr(s32*, s32*, const s32&);
extern "C" void func_0010BD30(void*, char*, s32, void*, Sp, f32);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, s32, void*, Sp);
extern "C" void GimSonicSpring2_SendSpringImpulse(Self* self) {
    M44 mtx;
    func_001FA1B0(&mtx, self->x260);
    void* h = func_001ED750(D_00872F48, 0, 0);
    CVector a = func_001F9D00(self->xC0);
    CVector e = func_0016F6D0(self->x1A4, func_001F93C0(func_001F9CF0(&mtx)));
    f32 f = self->x1A8;
    f32 g = self->x1AC / self->x1A4;
    bool b1 = self->x1B0 != 0;
    bool b2 = self->x1B4 != 0;
    bool b3 = self->x1B8 != 0;
    func_0010BD30(self->x20, D_007F8E60, 0x49, h, func_003FE820(a, e, f, g, b1, b2, b3), 0.0f);
    s32 m = 2;
    InvokeTargetByIdWithFileLine(self->x20, D_007F8E60, 0x4F, h, Message_MsgActionChain_MakeSharedPtr(&self->x198, &self->x19C, m));
}
/* GimSonicSpring2_SendSpringImpulse was func_0042BD70 (address 0x0042BD70); evidence: analysis/naming/names.csv */
