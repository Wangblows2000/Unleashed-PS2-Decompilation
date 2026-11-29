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
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r);
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct Snd { s32 h; s32 id; s32 keep; };
struct T {
    u8 p0[0xE8]; void* uE8; u8 p1[0x598 - 0xEC]; UnkSharedPtr u598; u8 u5A0[0x624 - 0x5A0];
    f32 u624; f32 u628; u8 p2[0x638 - 0x62C]; s32 u638; s32 u63C; s32 u640; s32 u644[20];
    u8 p3[0x828 - 0x694]; Snd u828; Snd u834;
};
extern void* D_00872F48;
extern "C" char D_00999200[];
extern "C" char D_009991E0[];
extern "C" s32 func_000DBC80(void*, const char*);
extern "C" void func_001F7BD0(T*, s32, s32);
extern "C" UnkSharedPtr func_001EDAF0(void*, s32);
extern "C" void func_009940E0(T*);
extern "C" void func_00994F90(T*, s32);
extern "C" UnkSharedPtr func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
extern "C" void func_00995A00(T*, Snd*, s32, s32);
extern "C" void func_00994BF0(T* t) {
    t->u638 = t->u640 = func_000DBC80(t->uE8, D_00999200);
    t->u624 = 0.03f;
    t->u628 = -0.003f;
    for (s32 i = 0; i < 20; i++) t->u644[i] = -1;
    t->u63C = -1;
    t->u828.h = -1;
    t->u828.id = 0x31EAE;
    t->u828.keep = 1;
    t->u834.h = -1;
    t->u834.id = 0x41EAE;
    t->u834.keep = 1;
    func_001F7BD0(t, 2, 0x10003E8);
    {
        UnkSharedPtr p = func_001EDAF0(D_00872F48, 1);
        t->u598 = p;
    }
    func_009940E0(t);
    func_00994F90(t, 0);
    {
        CO_0098D2F0_0098F3A0 s(D_009991E0);
        func_001620C0(t->u5A0, s, 0.0f);
    }
    func_00995A00(t, &t->u828, 0, 1);
}
