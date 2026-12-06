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
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    template <class Y> UnkSharedPtr(const Y& r) : px(r.px), pn(r.pn) {}
};
#endif
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
typedef CVector_ENM_DAY V;
struct M924B50 { f32 m[16]; M924B50() {} };
struct boost_detail_sp_counted_base_ENM_DAY {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base_ENM_DAY() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base_ENM_DAY() {}
};
struct std_exception_ENM_DAY {
    virtual ~std_exception_ENM_DAY() {}
};
struct std_bad_alloc_ENM_DAY : std_exception_ENM_DAY {
};
extern "C" void func_000D15C0(const std_exception_ENM_DAY& e);
class CMessage_ENM_DAY {
public:
    s32 a;
    u8 pad4[8];
    CMessage_ENM_DAY() : a(0) {}
    virtual ~CMessage_ENM_DAY() {}
};
class CMessageTypeGet_ENM_DAY : public CMessage_ENM_DAY {
public:
    CMessageTypeGet_ENM_DAY() {}
    virtual ~CMessageTypeGet_ENM_DAY();
};
class Message_MsgIsBoost_ENM_DAY : public CMessageTypeGet_ENM_DAY {
public:
    u8 b10;
    Message_MsgIsBoost_ENM_DAY() : b10(0) {}
    virtual ~Message_MsgIsBoost_ENM_DAY();
};
struct boost_detail_sp_counted_impl_p_Message_MsgIsBoost_ENM_DAY : boost_detail_sp_counted_base_ENM_DAY {
    Message_MsgIsBoost_ENM_DAY* px_;
    boost_detail_sp_counted_impl_p_Message_MsgIsBoost_ENM_DAY(Message_MsgIsBoost_ENM_DAY* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgIsBoost_ENM_DAY();
};
extern "C" void func_008D2760(void* pn, Message_MsgIsBoost_ENM_DAY* p, Message_MsgIsBoost_ENM_DAY* q);
struct UnkSharedCount5528 {
    boost_detail_sp_counted_base_ENM_DAY* pi_;
    UnkSharedCount5528(Message_MsgIsBoost_ENM_DAY* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgIsBoost_ENM_DAY(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc_ENM_DAY());
        }
    }
    operator const UnkSharedCount&() const { return *(const UnkSharedCount*)this; }
    ~UnkSharedCount5528() {
        if (pi_ != 0) ((UnkSpCountedBase*)pi_)->release();
    }
};
struct UnkSharedPtr5528 {
    Message_MsgIsBoost_ENM_DAY* px;
    UnkSharedCount5528 pn;
    UnkSharedPtr5528(Message_MsgIsBoost_ENM_DAY* p) : px(p), pn(p) { func_008D2760(&pn, p, p); }
};
struct S_00924B50 {
    u8 pad0[0x20];
    u8 m20[0xAC];
    f32 fCC;
    u8 padD0[0x594 - 0xD0];
    void* p594;
    u8 pad598[0x9A8 - 0x598];
    s32 i9A8;
    u8 pad9AC[4];
    V v9B0;
    V v9C0;
    f32 f9D0;
    f32 f9D4;
    u8 pad9D8[0xA00 - 0x9D8];
    s32 iA00;
    u8 padA04[8];
    f32 fA0C;
    f32 fA10;
    u8 padA14[0xC94 - 0xA14];
    s32 iC94;
    u8 padC98[8];
    V vCA0;
    u8 padCB0[0x10];
    V vCC0;
    u8 padCD0[0xD10 - 0xCD0];
    V vD10;
    u8 padD20[0xC];
    s32 iD2C;
    s32 iD30;
    u8 padD34[8];
    s32 iD3C;
    s32 iD40;
    u8 padD44[0x1644 - 0xD44];
    s32 i1644;
    u8 pad1648[0x16E8 - 0x1648];
    f32 f16E8;
    u8 pad16EC[0x1700 - 0x16EC];
    s32 i1700;
    u8 pad1704[0x1770 - 0x1704];
    V v1770;
    V v1780;
};
extern "C" {
extern void* D_00872F48;
extern u8 D_009449D0[];
extern u8 D_009449C0[];
s32 func_00920220(S_00924B50* s, s32 a);
f32 SetObjectCharacter_vfunc01(S_00924B50* s);
f32 func_001EC500(f32 f);
f32 func_001EC4E0(f32 f);
V func_008CF260(V* d, const V& v);
V func_008CF250(const V& v, f32 f);
V func_008E4F30(const V& v, f32 f);
V func_008D0870(const V& a, const V& b);
V func_008D0AE0(const V& a, const V& b);
V func_001F9D00(const void* m);
void func_0039CCF0(void* p, const void* name, M924B50* m, void* base);
void func_0039C9E0(void* p, f32 f, s32 a, s32 b, s32 c);
s32 func_001ED750(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
void func_00921910(S_00924B50* s, V a, V b, s32 c, f32 e, s32 d, f32 f);
void func_0091FE20(S_00924B50* s, f32 f, V v);
}
extern "C" void func_00924B50(S_00924B50* s) {
    if (func_00920220(s, 1)) return;
    f32 old = s->f9D0;
    s->f9D0 += SetObjectCharacter_vfunc01(s);
    V unused;
    switch (s->i9A8) {
    case 0: {
        s32 a = (s32)func_001EC500(old);
        s32 b = (s32)func_001EC500(s->f9D4);
        a = (a + 1) * a / 2;
        b = (b + 1) * b / 2;
        func_008CF260(&s->vCC0, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(s->v9C0, s->v9B0), (f32)a), (f32)b), s->v9B0));
        if (s->i1700 == 0) s->i9A8++;
        if (s->f9D0 >= s->f9D4) s->f9D0 = old;
        break;
    }
    case 1: {
        s32 a = (s32)func_001EC500(old);
        s32 b = (s32)func_001EC500(s->f9D4);
        a = (a + 1) * a / 2;
        b = (b + 1) * b / 2;
        func_008CF260(&s->vCC0, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(s->v9C0, s->v9B0), (f32)a), (f32)b), s->v9B0));
        if (s->f9D0 < s->f9D4) break;
        if (s->i1644 != 0) {
        if (s->p594) {
            func_0039C9E0(s->p594, 0.2f, 8, 1, 0);
            s->fCC = 1.0f;
        }
        s->iD2C = 1;
        s->iC94 = 1;
        func_008CF260(&s->vD10, V(0.8f, 1.0f, 0.8f));
        s->iD3C = 1;
        s->iD40 = 0;
        s->fA0C = 0.0f;
        s->fA10 = func_001EC4E0(120.0f);
        s->i9A8++;
        } else {
            s->f9D0 = old;
        }
        break;
    }
    case 2: {
        M924B50 m;
        func_0039CCF0(s->p594, D_009449C0, &m, 0);
        if (func_001F9D00(&m).y < 1.0f) s->i9A8++;
    }
    default: {
        UnkSharedPtr5528 sp(new Message_MsgIsBoost_ENM_DAY());
        InvokeTargetByIdWithFileLine(s->m20, D_009449D0, 0xA94, func_001ED750(D_00872F48, 0, 0), sp);
        {
            V p(s->v1770);
            V q(s->v1780);
            p.z += s->vCC0.z - -15.0f;
            func_00921910(s, p, q, 0, (f32)s->iA00 * SetObjectCharacter_vfunc01(s), 0, 1.0f);
            if (s->iA00 > 0) {
                s->iA00--;
                s->f16E8 += SetObjectCharacter_vfunc01(s);
            }
        }
        if (s->iD2C != 0) {
            s->iC94 = 1;
            if (sp.px->b10) {
                func_008CF260(&s->vD10, V(0.6f, 1.0f, 0.6f));
            } else {
                func_008CF260(&s->vD10, V(0.8f, 1.0f, 0.8f));
            }
            func_008CF260(&s->vCC0, s->v9C0);
        } else {
            s->iC94 = 0;
            s->fA0C += SetObjectCharacter_vfunc01(s);
            if (s->fA0C >= s->fA10) {
                s->iD2C = 1;
                s->fA0C = 0.0f;
            } else {
                s32 n = (s32)func_001EC500(s->fA10);
                s32 di = (s32)((f32)n - func_001EC500(s->fA0C));
                u32 tri = (u16)((n + 1) * n / 2);
                u32 d = (u16)di;
                f32 lim = s->iD30 != 0 ? -25.0f : -20.0f;
                s->vCC0.z += (f32)d * (lim / (f32)tri);
            }
        }
        break;
    }
    }
    func_0091FE20(s, 2.0f, s->vCA0);
}
