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
struct T69Sp { void* px; UnkSharedCount pn; };
struct T69SpB {
    void* px;
    UnkSharedCount pn;
    T69SpB(const T69Sp& r) : px(r.px), pn(r.pn) {}
};
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct V3 { f32 x, y, z; V3(const CVector_ENM_DAY& c) : x(c.x), y(c.y), z(c.z) {} };
struct E925560 { s32 u0; u8 p4[4]; f32 t8; u8 pC[4]; };
struct G925560 { E925560* list; u32 n; };
struct S925560 {
    u8 p0[0x20];
    u8 u20[0xCC - 0x20];
    f32 uCC;
    u8 pD0[0x4D0 - 0xD0];
    u8 u4D0[0x594 - 0x4D0];
    void* u594;
    u8 p598[0x9A0 - 0x598];
    s32 u9A0;
    u8 p9A4[4];
    s32 u9A8;
    u8 p9AC[0xA14 - 0x9AC];
    f32 uA14;
    f32 uA18;
    f32 uA1C;
    f32 uA20;
    u8 pA24[0xA80 - 0xA24];
    void* uA80;
    u8 pA84[0xCC8 - 0xA84];
    f32 uCC8;
    u8 pCCC[0x170C - 0xCCC];
    s32 u170C;
    u8 p1710[0x173C - 0x1710];
    G925560* u173C;
    u8 p1740[0x1798 - 0x1740];
    s32 u1798;
    s32 u179C;
    E925560* entry(s32 i) {
        if (u179C < u1798) {
            s32 j = u179C << 3;
            G925560* g = (G925560*)(j + (s32)u173C);
            if ((u32)i < g->n) return &g->list[i];
            return 0;
        }
        return 0;
    }
};
extern "C" void* D_00872F48;
extern "C" u8 D_009449D0[];
extern "C" s32 func_00920030(S925560* s, s32 a, s32 b);
extern "C" void func_00926350(S925560* s, s32 n);
extern "C" f32 SetObjectCharacter_vfunc01(S925560* s);
extern "C" void func_00921910(S925560* s, f32 t, CVector_ENM_DAY* a, CVector_ENM_DAY* b, s32 c, s32 d, f32 u);
extern "C" f32 func_00238420(void* p);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 t);
extern "C" T69Sp Message_MsgEnablePlayerPad_ENM_DAY_MakeSharedPtr_ENM_DAY(const u8& t);
extern "C" s32 func_001ED750(void* p, s32 a, s32 b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, const T69SpB& sp);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" s32 func_002C5D30(s32 id, V3* p, s32 a, s32 b, f32 c);
inline void Start(S925560* s) {
    CVector_ENM_DAY a(2.0f, 0.5f, 15.0f);
    CVector_ENM_DAY b(0.0f, 1.0f, 0.0f);
    func_00921910(s, 30.0f * SetObjectCharacter_vfunc01(s), &a, &b, 0, 0, 1.0f);
}
extern "C" void func_00925560(S925560* s) {
    s->u9A0 = func_00920030(s, 4, 10000);
    if (s->u9A0 < 0) {
        func_00926350(s, 3);
        return;
    }
    {
        CVector_ENM_DAY a(2.0f, 0.5f, 15.0f);
        CVector_ENM_DAY b(0.0f, 1.0f, 0.0f);
        func_00921910(s, 30.0f * SetObjectCharacter_vfunc01(s), &a, &b, 0, 0, 1.0f);
    }
    s->uA20 = s->entry(s->u9A0)->t8;
    s->uA14 = func_00238420(s->uA80);
    s->uA18 = s->uA14 - s->uCC8;
    s->uA1C = s->uA18;
    s->u9A8 = 0;
    if (s->u594) {
        func_0039C9E0(s->u594, 7, 1, 0, 0.2f);
        s->uCC = 1.0f;
    }
    {
        u8 t = 0;
        T69Sp sp = Message_MsgEnablePlayerPad_ENM_DAY_MakeSharedPtr_ENM_DAY(t);
        T69SpB c(sp);
        InvokeTargetByIdWithFileLine(s->u20, D_009449D0, 0x575, func_001ED750(D_00872F48, 0, 0), c);
    }
    if (s->u170C < 0) {
        V3 p(func_001F9D00(s->u4D0));
        s->u170C = func_002C5D30(0x132AE, &p, 0, 0, 0.0f);
    }
}
