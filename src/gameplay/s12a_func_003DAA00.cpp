#include "common.h"
class S12aCnt { public: s64 use; s64 weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
class S12aCount { public: S12aCnt* pi;
    S12aCount(const S12aCount& r) : pi(r.pi) { if (pi != 0) pi->use++; }
    ~S12aCount() { if (pi != 0) pi->release(); }
};
class S12aSPD { public: void* px; S12aCount pn; };
class S12aSP { public: void* px; S12aCount pn;
    S12aSP(const S12aSPD& r) : px(r.px), pn(r.pn) {}
};
extern "C" char D_007F4440[];
extern "C" char D_007F4458[];
extern "C" char D_007F4460[];
struct S12aObj {
    char pad[0x20]; char m20[0x1AC - 0x20]; void* m1AC; char p1b0[0x220 - 0x1B0];
    char m220[0x248 - 0x220]; u8 b248; u8 b249; u8 b24A; char p24b; f32 f24C;
    char p250[0x270 - 0x250]; s32 m270;
};
extern "C" s32 func_003EC680();
extern "C" void func_003D83D0(void*, f32);
struct S12aFv { f32 v; S12aFv(f32 x) : v(x) {} };
extern "C" S12aSPD func_003DBB30(const S12aFv&);
extern "C" S12aSPD Message_MsgEndEvilAction_MakeSharedPtr(const char*);
extern "C" u32 func_003DB010(S12aObj*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, u32, S12aSP);
extern "C" void func_001F8130(void*, s32);
extern "C" void func_003DB040(S12aObj*, s32);
extern "C" s32 func_003DAF80(S12aObj*);
extern "C" void func_003DAA00(S12aObj* s, f32 dt) {
    if (s->b24A == 0) {
        if (func_003EC680()) {
            s->b24A++;
            s->f24C += dt;
        }
    } else {
        s->f24C += dt;
    }
    f32 t = s->f24C;
    S12aFv tv(t);
    func_003D83D0(s->m220, t);
    InvokeTargetByIdWithFileLine(s->m20, D_007F4440, 0x13A, func_003DB010(s), func_003DBB30(tv));
    if (t >= 1.0f) {
        InvokeTargetByIdWithFileLine(s->m20, D_007F4440, 0x13E, func_003DB010(s), Message_MsgEndEvilAction_MakeSharedPtr(D_007F4458));
        func_001F8130(s->m1AC, 1);
        s->m270 = 0;
        s->b249++;
        func_003DB040(s, 0);
        func_003DB040(s, 1);
    } else if (t <= 0.0f && func_003DAF80(s)) {
        InvokeTargetByIdWithFileLine(s->m20, D_007F4440, 0x14D, func_003DB010(s), Message_MsgEndEvilAction_MakeSharedPtr(D_007F4460));
        s->b248 = 0;
        s->b249 = 0;
    }
}
