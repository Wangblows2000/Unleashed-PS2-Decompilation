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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
class CVector;
extern "C" void func_001F94C0(CVector* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
typedef CVector V;
struct S18 { char pad[0x114]; u32 m114; char pad1[0x18]; u8 m130[0x160]; u8 m290[0x1D4]; u8 b464; };
extern u32 D_00870B9C;
extern f32 D_00872E4C;
extern "C" char D_007B1930[];
extern "C" V D_007C2DD0;
extern "C" {
UnkSharedPtr Message_MsgGetReactionPlateInfo_MakeSharedPtr();
void func_0016E8B0(S18* s, const char* f, s32 l, void* a, UnkSharedPtr sp);
V func_0016DE60(S18* s);
V func_000ED2F0(void* a, const V& b);
V func_001F93C0(const V& v);
s32 func_00167510(u32 a, u32* out, f32* scale, s32 id);
f32 func_00167660(u32 a);
V func_0016F6D0(const V& v, f32 f);
V func_000DB420(void* d, const V& s);
V func_00189010(S18* s);
V func_0016FF70(const V& v);
void func_0016E760(S18* s, const CO_000DCC90_000D2760& c);
}
extern "C" void func_00189FD0(S18* s, void* arg) {
    V d;
    if (arg) {
        u32 h;
        f32 sc;
        UnkSharedPtr x = Message_MsgGetReactionPlateInfo_MakeSharedPtr();
        func_0016E8B0(s, D_007B1930, 0x1183, arg, x);
        f32 lim;
        func_000DB420(&d, func_0016F6D0(func_001F93C0(func_000ED2F0((char*)x.px + 0x20, func_0016DE60(s))),
            func_00167510(s->m114, &h, &sc, 0x24) ? sc * func_00167660(h) : D_00872E4C));
    } else {
        func_000DB420(&d, D_007C2DD0);
    }
    func_000DB420(s->m290, func_0016FF70(func_00189010(s)));
    func_000DB420(s->m130, d);
    s->b464 = 1;
    func_0016E760(s, CO_000DCC90_000D2760(D_00870B9C));
}
