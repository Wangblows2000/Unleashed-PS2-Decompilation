#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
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
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, s32);
extern "C" void func_00109F00(void*, s32, void*);
extern void* D_00872D88;
extern s8 D_008743C8;
extern "C" u8 D_0099FD40[];
extern "C" u8 D_009A0090[];
static inline void* Mgr4() {
    if (!D_00872D88) {
        if (!D_008743C8) {
            CMessageManager_Construct(D_0099FD40);
            __register_global_object(D_0099FD40, (void*)CMessageManager_Destruct, D_009A0090);
            D_008743C8 = 1;
        }
        D_00872D88 = D_0099FD40;
    }
    return D_00872D88;
}
extern "C" void func_001F9760(void*, const void*);
struct CVector_LANCER {
    f32 x, y, z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
extern "C" const CVector_LANCER D_007C2DD0;
extern "C" const Q D_007C2DC0;
struct CC_DisplayerBase_2 { char pad[0x10]; CC_DisplayerBase_2(); };
struct E { s32 a; s32 b; s32 c; s32 d; };
struct V370 { virtual void v0(); virtual void v1(); virtual void v2(s32); };
struct N { char pad[0x14]; s32 w14; };
extern "C" void* func_001F7C90(s32, s32);
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, N*);
extern void* D_00872F48;
extern "C" UnkSharedPtr func_001EDAF0(void*, s32);
struct B1 { char pad[0x1C];
    virtual ~B1(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
struct B2 { char pad[0x28]; virtual void w0(); };
struct CC_Enemy_2 : B1, B2 { char p4C[0x590 - 0x4C]; CC_Enemy_2(s32, f32, f32); };
class BossEggLancerNapalm : public CC_Enemy_2 {
public:
    u8 b590; char p591[3]; UnkSharedPtr sp594; E a59C[3];
    s32 w5CC; s32 w5D0; s32 w5D4; s32 w5D8; s32 w5DC; s32 w5E0; s32 w5E4; s32 w5E8; f32 f5EC;
    CVector_LANCER v5F0; CVector_LANCER v600; Q q610; CVector_LANCER v620; CVector_LANCER v630; CVector_LANCER v640;
    CVector_LANCER v650; CVector_LANCER v660; s32 w670; s32 w674; char p678[0x69C - 0x678];
    UnkSharedPtr sp69C; CC_DisplayerBase_2 m6A4;
    BossEggLancerNapalm();
};
BossEggLancerNapalm::BossEggLancerNapalm()
    : CC_Enemy_2(0, 0.0f, 0.0f), b590(0), sp594(), w5CC(0), w5D4(0), w5D8(0), w5DC(0), w5E0(0), f5EC(0.0f),
      v5F0(D_007C2DD0), v600(D_007C2DD0), q610(D_007C2DC0), v620(D_007C2DD0), v630(D_007C2DD0), v640(D_007C2DD0),
      v650(D_007C2DD0), v660(D_007C2DD0), w670(0), w674(0), sp69C() {
    sp69C.reset();
    for (u32 i = 0; i < 3; i++) {
        a59C[i].a = 0;
        a59C[i].b = -1;
        a59C[i].c = 0;
        a59C[i].d = -1;
    }
    func_00109F00(Mgr4(), 1, (B2*)this);
    sp594 = func_001EDAF0(D_00872F48, 1);
    void* p = func_001F7C90(1, 0x2D);
    ((V370*)((char*)this + 0x370))->v2(func_000FDA10(func_000FDA10(p, 0), 4)->w14);
    func_000DA520((char*)this + 0x4B0, (char*)this + 0x370, func_000FDA10(p, 1));
    *(void**)((char*)this + 0xE8) = (char*)this + 0x370;
}
