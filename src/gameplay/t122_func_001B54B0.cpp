#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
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
        if (pi_ != 0) ++pi_->use_count_;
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
class UnkVirt_001B54B0 {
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
class O : public UnkVirt_001B54B0 { public: char p0[0x114 - 4]; void* m114; char p1[0x120 - 0x118]; char m120[4]; };
extern "C" {
extern char* D_00870F28;
extern char* D_00870F24;
extern f32 D_00872EC0;
extern char D_007AE7C0[];
extern char D_007A8CB0[];
O* func_00164070(void* self);
s32 func_00178630(void* a, s32 b);
UnkSharedPtr func_00163F10(void* self, const UnkStr& s, f32 f);
void func_001856D0(O* o, s32 a);
s32 func_00167510(void* a, void** p, f32* f, s32 id);
f32 func_00167660(void* p);
f32 func_00184230(O* o);
UnkSharedPtr func_00164410(void* self);
void* __dynamic_cast(void* p, s32 a, void* b, void* c, s32 d);
s32 func_00176C10(void* a, s32 b);
void func_0016E2C0(O* o, s32 a);
s32 func_00191D50(O* o, s32 a);
void func_00191D70(O* o);
void func_00177890(void* self);
}
extern "C" void func_001B54B0(void* self) {
    O* o = func_00164070(self);
    if (func_00178630(o->m120, 0xD)) {
        func_00163F10(self, UnkStr(D_00870F28), 0.0f);
        return;
    }
    o->v36(0x1F);
    func_001856D0(o, 0x1B);
    f32 x;
    void* p; f32 k;
    if (func_00167510(o->m114, &p, &k, 0x9A)) x = k * func_00167660(p);
    else x = D_00872EC0;
    if (func_00184230(o) > x) {
        func_00163F10(self, UnkStr(D_00870F24), 0.0f);
        return;
    }
    void* c = __dynamic_cast(func_00164410(self).px, 0, D_007AE7C0, D_007A8CB0, 0);
    if (func_00176C10(c, 4)) func_0016E2C0(o, 0xB6);
    else func_0016E2C0(o, 3);
    if (func_00191D50(o, 0xA)) func_00191D70(o);
    func_00177890(self);
}
