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
struct SpObj { void* px; UnkSharedCount pn; };
struct SpBase { void* px; UnkSharedCount pn; SpBase(const SpObj& o) : px(o.px), pn(o.pn) {} };
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
extern "C" void func_001FA490(void*, const void*);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct UnkMgr_00994D90;
extern "C" UnkMgr_00994D90* D_00873234;
extern "C" void func_002AF3C0(void* self);
extern "C" void func_002AF400(void* self, s32 flags);
extern "C" u8 D_009A6450[];
extern "C" s8 D_00874350;
extern "C" u8 D_009A64E0[];
inline UnkMgr_00994D90* get_mgr() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            __register_global_object(D_009A6450, (void*)func_002AF400, D_009A64E0);
            D_00874350 = 1;
        }
        D_00873234 = (UnkMgr_00994D90*)D_009A6450;
    }
    return D_00873234;
}
extern "C" u8 D_0077F760[];
extern "C" char D_009A4530[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
struct Idx { s32 v; };
extern "C" Idx D_008731FC;
struct CC_009957F0;
extern "C" void func_009957C0(CC_009957F0*);
extern "C" void func_00995550(CC_009957F0*, unsigned long, s32);
struct CC_009957F0 {
    u64 w[2];
    CC_009957F0();
    void set(const s32& n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), D_009A4530);
            func_0067B560();
        }
        func_00995550(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_009957F0 makeBits1(Idx a) {
    s32 arr[1];
    arr[0] = a.v;
    CC_009957F0 t;
    func_009957C0(&t);
    for (u32 i = 0; i < 1; i++) t.set(arr[i]);
    return t;
}
struct UnkBits_00994D90 : public CC_009957F0 {
    UnkBits_00994D90(Idx a) { static_cast<CC_009957F0&>(*this) = makeBits1(a); }
} __attribute__((aligned(16)));
struct G { u8 pad[0xD0]; CVector_MORAY vD0; };
extern "C" G* D_00872F48;
extern "C" const CVector_MORAY D_007C2DD0;
extern "C" u8 D_009A4300[];
extern "C" s32 D_009A42D8[];
extern "C" s32 D_009A42F8[];
struct S { u8 p0[4]; u16 h4; u8 p6[0x610 - 6]; CVector_MORAY v610; u8 p620[0x640 - 0x620]; s32 w640; s32 w644; u8 p648[0x658 - 0x648]; s32 w658; s32 w65C; };
struct Msg { u32 w0; u8 p4[0xC]; u8 u10[4]; };
extern "C" void Vec3_Normalize(CVector_MORAY*);
extern "C" void func_001F94D0(CVector_MORAY*, f32);
extern "C" CVector_MORAY func_00987960(const CVector_MORAY*, const CVector_MORAY*);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" s32 func_00995750(void*, s32);
extern "C" s32 func_002A5FC0(CC_009957F0*);
extern "C" SpObj Message_MsgDamage_MORAY_MakeSharedPtr_MORAY(const s32&, const CVector_MORAY&, const CVector_MORAY&);
extern "C" SpObj Message_MsgDamage_MORAY_MakeSharedPtr_2_MORAY(const s32&, const CVector_MORAY&, const CVector_MORAY&);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, SpBase sp);
extern "C" void func_002AFBD0(UnkMgr_00994D90*, s32);
extern "C" void func_002AFC50(UnkMgr_00994D90*, s32);
extern "C" s32 func_00994D90(S* self, Msg* m) {
    s32 r1;
    s32 r2;
    if (self->h4 & 1) return 0;
    if (self->w65C == 1) return 1;
    CVector_MORAY a(D_00872F48->vD0);
    CVector_MORAY b(a);
    Vec3_Normalize(&b);
    func_00984220(&b, &func_00987960(&a, &b));
    CVector_MORAY c(self->v610);
    func_001F94D0(&c, 1.0f);
    if (!func_00995750(m->u10, D_009A42D8[0])) {
        if (self->w658 == 0) {
            Idx i = D_008731FC;
            r1 = func_002A5FC0(&UnkBits_00994D90(i));
            InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_009A4300, 0x1B5, m->w0, Message_MsgDamage_MORAY_MakeSharedPtr_MORAY(r1, b, c));
            func_002AFBD0(get_mgr(), self->w640);
            self->w640 = -1;
            func_002AFC50(get_mgr(), self->w644);
            self->w644 = -1;
            self->h4 |= 1;
        }
    } else if (!func_00995750(m->u10, D_009A42F8[0]) && self->w658 == 1) {
        Idx i = D_008731FC;
        r2 = func_002A5FC0(&UnkBits_00994D90(i));
        InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_009A4300, 0x1C5, m->w0, Message_MsgDamage_MORAY_MakeSharedPtr_2_MORAY(r2, b, D_007C2DD0));
    }
    return 1;
}
