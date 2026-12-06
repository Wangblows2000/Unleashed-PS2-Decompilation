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
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
};
class UnkVirt_008F0470 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
struct SpObj { void* px; UnkSharedCount pn; };
extern "C" {
extern void* D_00872F48;
extern u8 D_00975BD8[];
extern u8 D_00975BE0[];
s32 func_0039CCF0(void*, const void*, M40*, M40*);
CVector_ENM_NIGH func_001F9D00(const M40&);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
SpObj Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const s32& a, const CVector_ENM_NIGH& b, const CVector_ENM_NIGH& c);
void* func_001ED750(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, SpObj sp);
void func_008F1B80(void* p, s32 a);
}
extern "C" s32 func_008F0470(UnkVirt_008F0470* self) {
    u8* s = (u8*)self;
    if (*(s32*)(s + 0xA5C) != 0) {
        s32 z;
        CVector_ENM_NIGH pos(*(CVector_ENM_NIGH*)(s + 0x520));
        M40 m(self->v24());
        M40 m2;
        if (func_0039CCF0(*(void**)(s + 0x594), D_00975BD8, &m2, &m)) {
            func_008D0250(&pos, func_001F9D00(m2));
        }
        z = 0;
        CVector_ENM_NIGH v(*(CVector_ENM_NIGH*)(s + 0xA70));
        func_001F94D0(&v, 10.0f);
        {
            SpObj t = Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(z, pos, v);
            InvokeTargetByIdWithFileLine(s + 0x20, D_00975BE0, 0x267, func_001ED750(D_00872F48, 0, 0), t);
        }
        if (*(s32*)(s + 0xB0C) == 2) {
            func_008F1B80(self, 0x635AE);
        }
        return 1;
    }
    return 0;
}
