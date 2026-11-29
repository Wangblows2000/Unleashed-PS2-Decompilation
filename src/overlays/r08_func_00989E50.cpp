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
struct O { u8 p0[0x9E4]; s32 u9E4; u8 p9E8[0xA60 - 0x9E8]; u8 uA60[4]; };
extern "C" const char* D_0099D030[];
extern "C" const char* D_0099D080[];
extern "C" const char* D_0099D0C8[];
extern "C" const char* D_0099D0F8[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00993B40_009968C0& a, f32 f);
static inline void st2(O* s, s32 k, const char* const* tab) {
    s->u9E4 = k;
    func_001620C0(s->uA60, CO_00993B40_009968C0(tab[0]), 0.0f);
}
static inline void st(O* s, s32 k, const char* const* tab) {
    const char* name = tab[0];
    s->u9E4 = k;
    func_001620C0(s->uA60, CO_00993B40_009968C0(name), 0.0f);
}
extern "C" s32 func_00989E50(O* s, u32 n) {
    switch (n) {
    case 0:
        st(s, 0, D_0099D030);
        break;
    case 1:
        st2(s, 1, D_0099D080);
        break;
    case 2:
        st2(s, 2, D_0099D0C8);
        break;
    case 3:
        st2(s, 3, D_0099D0F8);
        break;
    case 4:
        st2(s, 4, D_0099D080);
        break;
    case 5:
        st2(s, 5, D_0099D030);
        break;
    case 6:
        st2(s, 6, D_0099D030);
        break;
    }
    return 1;
}
