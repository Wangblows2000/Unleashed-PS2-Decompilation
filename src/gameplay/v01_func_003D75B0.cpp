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
struct Self { char pad0[0x20]; char x20[0xA0]; char xC0[0xD4]; s32 x194; s32 x198; s32 x19C; f32 x1A0; f32 x1A4; s32 x1A8; };
extern void* D_00872F48;
extern "C" char D_007F3530[];
extern "C" char D_007F3540[];
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_001F9CF0(void*);
extern "C" CVector func_001F9C80(void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" SpD Message_MsgApplyImpulse_MakeSharedPtr(const CVector&, const CVector&, const CVector&, const f32&, const bool&, const s32&, char*);
extern "C" SpE Message_MsgActionChain_MakeSharedPtr(s32*, s32*, const s32&);
extern "C" void func_0010BD30(void*, char*, s32, void*, Sp, f32);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, s32, void*, Sp);
extern "C" void GimSonicDashPanel_SendApplyImpulse(Self* self) {
    void* h = func_001ED750(D_00872F48, 0, 0);
    CVector a = func_001F9D00(self->xC0);
    CVector b = func_001F9CF0(self->xC0);
    CVector e = func_0016F6D0(self->x1A4, func_001F93C0(func_001F9C80(self->xC0)));
    f32 f = self->x1A0;
    bool on = self->x1A8 != 0;
    s32 n = 1;
    if (self->x19C == 1) n = 3;
    func_0010BD30(self->x20, D_007F3540, 0x15E, h, Message_MsgApplyImpulse_MakeSharedPtr(a, b, e, f, on, n, D_007F3530), 0.0f);
    s32 m = 2;
    InvokeTargetByIdWithFileLine(self->x20, D_007F3540, 0x164, h, Message_MsgActionChain_MakeSharedPtr(&self->x194, &self->x198, m));
}
/* GimSonicDashPanel_SendApplyImpulse was func_003D75B0 (address 0x003D75B0); evidence: analysis/naming/names.csv */
