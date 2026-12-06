#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(u32 s); ~CO_000DCC90_000D2760(); };
class UnkCnt_003BECF0 {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkCnt_003BECF0();
    virtual void dispose();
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
struct SC {
    UnkCnt_003BECF0* pi_;
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
class boost_any_placeholder {
public:
    virtual ~boost_any_placeholder() {}
};
class boost_any_holder_bool : public boost_any_placeholder {
public:
    u8 b4;
    boost_any_holder_bool(u8 b) : b4(b) {}
    virtual ~boost_any_holder_bool();
};
struct UnkOwner {
    boost_any_placeholder* p;
    UnkOwner() {}
    UnkOwner(boost_any_placeholder* q) : p(q) {}
    ~UnkOwner() { delete p; }
    void swap(UnkOwner& o) { boost_any_placeholder* t = p; p = o.p; o.p = t; }
    void reset(boost_any_placeholder* q) { UnkOwner(q).swap(*this); }
};
struct Holder { char pad[0xC]; UnkOwner own; };
class UnkVirt_003BECF0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36(s32 n);
};
struct Self { char pad[0x28]; u8 m28[4]; };
extern "C" {
extern u32 D_00871D44;
extern u32 D_00871D40;
extern u8 D_00871D48;
UnkVirt_003BECF0* func_00164070(Self* s);
s32 func_00182E50(UnkVirt_003BECF0* o);
void func_0016E2C0(UnkVirt_003BECF0* o, s32 n);
Holder* func_001761D0(void* m, const CO_000DCC90_000D2760& n);
SP func_00163F10(Self* s, const CO_000DCC90_000D2760& n, f32 f);
s32 func_001DBA90(UnkVirt_003BECF0* o, Self* s);
s32 func_0016E010(UnkVirt_003BECF0* o, s32 n);
void func_001843F0(UnkVirt_003BECF0* o);
s32 func_001856C0(UnkVirt_003BECF0* o, s32 n);
void func_0016E760(UnkVirt_003BECF0* o, const CO_000DCC90_000D2760& n);
}
extern "C" char D_007F1E58[];
extern "C" void CSonicStateBobsleighJump_Update(Self* self) {
    UnkVirt_003BECF0* o = func_00164070(self);
    if (func_00182E50(o)) {
        func_0016E2C0(o, 0xC9);
        {
            CO_000DCC90_000D2760 n((u32)D_007F1E58);
            UnkOwner& w = func_001761D0(self->m28, n)->own;
            w.reset(new boost_any_holder_bool(D_00871D48));
        }
        func_00163F10(self, CO_000DCC90_000D2760(D_00871D44), 0.0f);
        o->v36(0x18);
        return;
    }
    if (func_00182E50(o) || !func_001DBA90(o, self)) {
        if (func_0016E010(o, 1)) func_001843F0(o);
        if (!func_001856C0(o, 0x36)) {
            func_0016E760(o, CO_000DCC90_000D2760(D_00871D40));
        }
    }
}
/* CSonicStateBobsleighJump_Update was func_003BECF0 (address 0x003BECF0); evidence: analysis/naming/names.csv */
