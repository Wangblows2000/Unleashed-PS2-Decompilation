#include "common.h"
class UnkCounted {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkCounted();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkCounted* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" void func_000DCC90(void* s, const char* p);
extern "C" void func_000D2760(void* s, s32 f);
struct Str {
    u32 b[3];
    Str(const char* p) { func_000DCC90(this, p); }
    ~Str() { func_000D2760(this, -1); }
};
class UnkVirt_00377C30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(const Str& s);
    char pad[0x114 - 4]; void* p114;
};
struct S { char pad[0x78]; u8 b78; };
extern "C" f32 D_008733C4;
extern "C" char D_007ECAC0[], D_007ECAE8[];
extern "C" UnkVirt_00377C30* func_00164070();
extern "C" UnkSharedPtr Message_MsgStartCrashWall_MakeSharedPtr();
extern "C" s32 func_0016EA00(UnkVirt_00377C30* p);
extern "C" void func_0016E960(UnkVirt_00377C30* p, const char* n, s32 k, s32 a, UnkSharedPtr sp, f32 t);
extern "C" void func_0020A4C0(S* s, s32 a);
extern "C" s32 func_00167510(void* o, void** e, f32* out, s32 key);
extern "C" f32 func_00167660(void* e);
extern "C" void func_0020A4B0(S* s, f32 t);
extern "C" void func_0016E2C0(UnkVirt_00377C30* p, s32 k);
extern "C" void func_00209FB0(S* s);
extern "C" void CPlayerSpeedStateCrashWallSlight_vfunc04(S* s) {
    UnkVirt_00377C30* p = func_00164070();
    {
        UnkSharedPtr sp = Message_MsgStartCrashWall_MakeSharedPtr();
        func_0016E960(p, D_007ECAC0, 0x12, func_0016EA00(p), sp, 0.0f);
    }
    func_0020A4C0(s, 1);
    p->v35(Str(D_007ECAE8));
    void* e;
    f32 sc;
    f32 v;
    if (func_00167510(p->p114, &e, &sc, 0x2C)) v = sc * func_00167660(e);
    else v = D_008733C4;
    func_0020A4B0(s, v);
    func_0016E2C0(p, 0x37);
    s->b78 = 0;
    func_00209FB0(s);
}
/* CPlayerSpeedStateCrashWallSlight_vfunc04 was func_00377C30 (address 0x00377C30); evidence: analysis/naming/names.csv */
