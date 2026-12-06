#include "common.h"
class UnkVirt_001DCE50 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkVirt_001DCE50* pi;
    SC() : pi(0) {}
    ~SC() { if (pi != 0) pi->release(); }
    void swap(SC& r) { UnkVirt_001DCE50* t = r.pi; r.pi = pi; pi = t; }
};
struct SP {
    void* px;
    SC pn;
    SP() : px(0) {}
    void swap(SP& r) { void* t = px; px = r.px; r.px = t; pn.swap(r.pn); }
    void reset() { SP().swap(*this); }
};
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_000D2760(void*, s32);
struct Str {
    u32 w[3];
    Str(const char* s) { func_000DCC90(this, s); }
    ~Str() { func_000D2760(this, -1); }
};
extern "C" s32 D_00871310;
extern "C" const char* D_00871074;
extern "C" const char* D_00871068;
extern "C" s32 func_001DD5C0(void*);
extern "C" void func_0016E580(void*, const Str&);
extern "C" void func_0016E760(void*, const Str&);
extern "C" void CPlayerSpeedContext_Request2DPath(void*, f32);
extern "C" void func_001E4D50(void*);
struct S { char pad[0xE18]; SP a; SP b; char pad2[8]; s32 fE30; };
extern "C" void func_001DCE50(S* s, s32 flag) {
    if (func_001DD5C0(s)) {
        s->a.reset();
        s->b.reset();
        s->fE30 = D_00871310;
        func_0016E580(s, Str(D_00871074));
        if (flag) func_0016E760(s, Str(D_00871068));
        CPlayerSpeedContext_Request2DPath(s, 50.0f);
        func_001E4D50(s);
    }
}
