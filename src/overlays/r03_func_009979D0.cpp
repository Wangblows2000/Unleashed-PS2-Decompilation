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
struct CVector_MORAY { f32 x, y, z; virtual ~CVector_MORAY() {} };
struct CC_002F3800 { s32 w; CC_002F3800(void*, s32); };
extern "C" u8 D_0077F760[];
extern "C" char D_009A4530[];
extern "C" u8 D_009A4680[];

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
extern "C" void* func_00109970(char*, s32);
extern "C" CVector_MORAY func_00212E20(void*);
extern "C" CVector_MORAY func_002119F0(void*);
extern "C" s32 func_002A5FC0(CC_009957F0*);
extern "C" SpObj Message_MsgDamage_MORAY_MakeSharedPtr_4_MORAY(const s32&, const CVector_MORAY&, const CVector_MORAY&);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, SpObj sp);
extern "C" s32 func_009979D0(char* self, u32* p) {
    s32 r;
    CVector_MORAY a = func_00212E20(func_00109970(self, 0));
    CVector_MORAY b = func_002119F0(func_00109970(self, 0));
    CC_002F3800 h(self + 0x250, 0);
    Idx i = D_008731FC;
    CC_009957F0 m;
    m = makeBits1(i);
    r = func_002A5FC0(&m);
    SpObj sp = Message_MsgDamage_MORAY_MakeSharedPtr_4_MORAY(r, a, b);
    InvokeTargetByIdWithFileLine(self + 0x20, D_009A4680, 0x1BE, *p, sp);
    return 1;
}
