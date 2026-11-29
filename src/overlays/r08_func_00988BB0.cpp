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
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct CO_00993B40_009968C0 { u32 unk0, unk4, unk8; CO_00993B40_009968C0(const char*); ~CO_00993B40_009968C0(); };
struct CC_00996930 { CO_00993B40_009968C0 m; CC_00996930(const CO_00993B40_009968C0&); };
struct O {
    u8 p0[0xA60]; u8 uA60[0xAE0 - 0xA60]; s32 uAE0; u8 pAE4[0xAEC - 0xAE4]; s32 uAEC; u8 pAF0[0x10];
    char sB00[0x20]; char sB20[0x20]; char sB40[0x20];
};
extern "C" const char* const D_0099D148[];
extern "C" char* func_006819D8(char*, const char*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" CO_00993B40_009968C0* func_00164120(void*);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00993B40_009968C0& a, f32 f);
static inline void swapStr(char* a, char* b) {
    char tmp[40];
    func_006819D8(tmp, a);
    func_006819D8(a, b);
    func_006819D8(b, tmp);
}
extern "C" void func_00988BB0(O* s) {
    if (s->uAE0 == 0) {
        func_006819D8(s->sB00, D_0099D148[0]);
        func_006819D8(s->sB20, D_0099D148[0]);
        func_001620C0(s->uA60, CO_00993B40_009968C0(s->sB40), 0.0f);
        return;
    }
    if (func_00681890(s->sB20, D_0099D148[0]) == 0) {
        func_001620C0(s->uA60, CC_00996930(*(s->uAEC ? func_00164120(s->uA60) : &CO_00993B40_009968C0(s->sB40))).m, 0.0f);
        s->uAE0 = s->uAEC;
    } else {
        func_001620C0(s->uA60, CO_00993B40_009968C0(s->sB20), 0.0f);
        if (s->uAEC) {
            swapStr(s->sB20, s->sB00);
        } else {
            func_006819D8(s->sB00, s->sB20);
            func_006819D8(s->sB20, D_0099D148[0]);
        }
    }
}
