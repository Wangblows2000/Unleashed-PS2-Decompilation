#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
#endif
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
extern u32 D_0087142C;
extern u32 D_00871428;
extern u32 D_00871430;
extern "C" u8* func_00164070(void* self);
extern "C" f32 func_00184230(void* e);
extern "C" void func_0016E2C0(void* e, s32 f);
extern "C" bool func_001DC7A0(void* e);
extern "C" s32 func_0016DFC0(void* e, s32 f);
extern "C" s32 func_00182E50(void* e);
extern "C" s32 func_001DB6B0(void* e, void* self);
extern "C" s32 func_001E0840(void* e);
extern "C" void func_00176D90(void* self);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
static inline bool clear(void* e, s32 f) { bool r = false; if (!func_0016DFC0(e, f)) r = true; return r; }
extern "C" void func_0029C690(u8* self) {
    u8* e = func_00164070(self);
    if (func_00184230(e) <= 0.2f) {
        func_0016E2C0(e, 0xBA);
        func_00163F10(self, CO_000DCC90_000D2760(D_0087142C), 0.0f);
        return;
    }
    bool b = func_001DC7A0(e);
    bool c = clear(e, 0x1000);
    if (c && b) {
        func_00163F10(self, CO_000DCC90_000D2760(D_00871428), 0.0f);
    } else {
        if (b && func_00182E50(e) && func_001DB6B0(e, self)) return;
        if (func_001E0840(e)) {
            func_00163F10(self, CO_000DCC90_000D2760(D_00871430), 0.0f);
        } else {
            func_00176D90(self);
        }
    }
}
