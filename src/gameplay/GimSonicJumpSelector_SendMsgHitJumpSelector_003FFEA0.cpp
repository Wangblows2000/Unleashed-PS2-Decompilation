#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class Cnt { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SP {
    void* p; Cnt* volatile c;
    SP() {}
    SP(const SP& o) : p(o.p) { Cnt* t = o.c; c = t; if (t) ++c->use; }
    ~SP() { Cnt* s = c; if (s) { if (--s->use == 0) { s->dispose(); if (--s->weak == 0) s->destroy(); } } }
};
extern void* D_00872F48;
extern "C" char D_007F6090[];
extern "C" void* func_001ED750(void*, int, int);
extern "C" CVector func_001F9D00(const CVector&);
extern "C" CVector func_001F9C80(char*);
extern "C" CVector func_001F9CF0(char*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" SP Message_MsgHitJumpSelector_MakeSharedPtr(const CVector&, const CVector&, const f32&, const CVector&, const f32&, const bool&, const u32&);
extern "C" void func_0010BD30(void*, char*, int, void*, f32, SP);
extern "C" void GimSonicJumpSelector_SendMsgHitJumpSelector(char* t) {
    void* s0 = func_001ED750(D_00872F48, 0, 0);
    CVector a = func_001F9D00(*(CVector*)(t + 0xC0));
    CVector b = func_0016F6D0(func_001F9C80(t + 0xC0), *(f32*)(t + 0x1A0));
    CVector c = func_0016F6D0(func_001F9CF0(t + 0xC0), *(f32*)(t + 0x1A8));
    bool fl = *(u32*)(t + 0x1B0) != 0;
    u32 u = *(u32*)(t + 0x1B4);
    SP sp = Message_MsgHitJumpSelector_MakeSharedPtr(a, b, *(f32*)(t + 0x1A4), c, *(f32*)(t + 0x1AC), fl, u);
    func_0010BD30(t + 0x20, D_007F6090, 0x1EB, s0, 0.0f, sp);
}
/* GimSonicJumpSelector_SendMsgHitJumpSelector was func_003FFEA0 (address 0x003FFEA0); evidence: analysis/naming/names.csv */
