#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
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
    UnkSpCountedBase* pi_;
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
extern "C" void func_000DCC90(void* t, const char* s);
extern "C" void func_000D2760(void* t, s32 f);
struct UnkStr {
    u32 w0; char c[4]; u32 p;
    UnkStr(const char* s) { func_000DCC90(this, s); }
    ~UnkStr() { func_000D2760(this, -1); }
};
class UnkVirt_002095F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void v36(s32 a);
};
class O : public UnkVirt_002095F0 { public: char p0[0x114 - 4]; void* m114; };
struct Self { char p0[0x78]; u8 m78; };
extern "C" {
extern char* D_008712C0;
extern f32 D_00873054;
extern char D_007C4700[];
O* func_00164070(void* self);
UnkSharedPtr Message_MsgStartCrashWall_MakeSharedPtr();
s32 func_0016EA00(O* o);
void func_0016E960(O* o, char* s, s32 n, s32 m, UnkSharedPtr p, f32 f);
void func_0020A4C0(Self* self, s32 a);
s32 func_00167510(void* a, void** p, f32* f, s32 id);
f32 func_00167660(void* p);
f32 func_00185F00(O* o);
void func_0020A4B0(Self* self, f32 f);
void func_0016E2C0(O* o, s32 a);
void func_0016E760(O* o, const UnkStr& s);
void func_00209FB0(Self* self);
}
inline f32 K(O* o, s32 id) {
    void* p; f32 k;
    if (func_00167510(o->m114, &p, &k, id)) return k * func_00167660(p);
    return D_00873054;
}
extern "C" void CPlayerSpeedStateCrashWall_vfunc04(Self* self) {
    O* o = func_00164070(self);
    {
        UnkSharedPtr p = Message_MsgStartCrashWall_MakeSharedPtr();
        func_0016E960(o, D_007C4700, 0x12, func_0016EA00(o), p, 0.0f);
    }
    func_0020A4C0(self, 1);
    o->v36(0xE);
    f32 x = K(o, 0x15);
    if (func_00185F00(o) < x) {
        func_0020A4B0(self, 0.0f);
        self->m78 = 1;
        func_0016E2C0(o, 0x3B);
        o->v36(0x22);
    } else {
        x = K(o, 0x14);
        if (func_00185F00(o) < x) {
            func_0020A4B0(self, K(o, 0x2D));
            self->m78 = 0;
            func_0016E2C0(o, 0x39);
        } else {
            func_0016E760(o, UnkStr(D_008712C0));
            return;
        }
    }
    func_00209FB0(self);
}
/* CPlayerSpeedStateCrashWall_vfunc04 was func_002095F0 (address 0x002095F0); evidence: analysis/naming/names.csv */
