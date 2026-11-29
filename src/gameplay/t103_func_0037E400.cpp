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
extern "C" void func_000DCC90(void* s, const char* p);
extern "C" void func_000D2760(void* s, s32 f);
struct Str {
    u32 b[3];
    Str(const char* p) { func_000DCC90(this, p); }
    Str(const Str& o);
    ~Str() { func_000D2760(this, -1); }
};
extern "C" char D_007ECE38[], D_007ECE68[], D_007ECE58[], D_007ECE70[], D_007ECED8[], D_007ECE78[], D_007ECE90[], D_007ECE98[];
extern "C" char D_007ECE40[];
extern "C" s32 func_002F9560(void* s, const char* name);
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" UnkSharedPtr func_001620C0(void* o, const Str& s, f32 t);
struct S {
    char pad[0xA0C]; const char* name; char pA10[0xC04 - 0xA10]; char oC04[4];

};
inline s32 check(const char* name) {
    const char* tbl[8] = { D_007ECE38, D_007ECE68, D_007ECE58, D_007ECE70, D_007ECED8, D_007ECE78, D_007ECE90, D_007ECE98 };
    for (s32 i = 0; i < 8; i++) {
        if (func_00681890(name, tbl[i]) == 0) return 0;
    }
    return 1;
}
extern "C" void func_0037E400(S* s, const char* name) {
    if (func_002F9560(s, name) && check(name)) {
        s->name = D_007ECE40;
        func_001620C0(s->oC04, Str(D_007ECE40), 0.0f);
    } else {
        s->name = name;
        func_001620C0(s->oC04, Str(name), 0.0f);
    }
}
