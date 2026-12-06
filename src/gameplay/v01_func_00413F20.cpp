#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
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
class Base_00413F20 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
class Self : public Base_00413F20 {
public:
    char x20[0x1D0]; char x1F0[0x50]; char x240[0x40]; u8 x280; u8 x281; char pad282[0xA]; f32 x28C; f32 x290;
};
extern void* D_00872F48;
extern "C" char D_007F75D0[];
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" SpD Message_MsgGetVelocity_MakeSharedPtr(const CVector&);
extern "C" CVector func_001F9C80(void*);
extern "C" f32 func_001F96E0(const CVector&, const CVector&);
extern "C" SpE func_0032D540(const s32&);
extern "C" f32 func_00322830(void*);
extern "C" void func_0010BD30(void*, char*, s32, void*, Sp, f32);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, s32, void*, Sp);
extern "C" void func_00413F20(Self* self) {
    void* h = func_001ED750(D_00872F48, 0, 0);
    CVector v;
    InvokeTargetByIdWithFileLine(self->x20, D_007F75D0, 0x168, h, Message_MsgGetVelocity_MakeSharedPtr(v));
    f32 d = func_001F96E0(func_001F9C80(self->x240), v);
    f32 dist = d;
    if (dist < 40.0f) dist = 40.0f;
    s32 z = 0;
    func_0010BD30(self->x20, D_007F75D0, 0x17B, h, func_0032D540(z), 0.0f);
    f32 m = dist * (1.0f / func_00322830(self->x1F0));
    self->x28C = m * self->v1();
    self->x290 = dist;
    self->x280 = 1;
    self->x281 = 0;
}
