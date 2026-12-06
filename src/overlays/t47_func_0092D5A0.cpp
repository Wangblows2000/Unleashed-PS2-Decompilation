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
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
class CMessage_ENM_DAY { public: s32 a; s32 b, c; virtual ~CMessage_ENM_DAY() {} };
class Message_MsgIsBoost_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 flag;
    Message_MsgIsBoost_ENM_DAY() { a = 0; flag = 0; }
    virtual ~Message_MsgIsBoost_ENM_DAY() {}
};
struct M92D5A0 { f32 m[16]; };
class UnkVirt_0092D5A0 {
public:
    char p0[4];
    u16 f4;
    char p6[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41();
    virtual void v42(Message_MsgIsBoost_ENM_DAY* o);
};
class UnkDel_0092D5A0 { public: virtual ~UnkDel_0092D5A0(); };
struct O92D5A0 : UnkVirt_0092D5A0 {
    u16 pad20;
    u8 pad22[0x9D4 - 0x22];
    s32 i9D4;
    u8 pad9D8[0xA0C - 0x9D8];
    u8 vA0C[0xA6C - 0xA0C];
    s32 iA6C;
    UnkDel_0092D5A0* pA70;
};
extern "C" {
extern void* D_00872F48;
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948B20[];
extern u32 D_009454B8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 a, M92D5A0* b, s32 c, s32 d);
s32 func_00278A50(void* o);
UnkVirt_0092D5A0* func_001ED790(void* p, s32 a, s32 b);
void func_0092CDD0(void* o, f32 a, f32 b);
void func_001FA490(M92D5A0* d, const void* s);
void func_001FA090(M92D5A0* m, f32 x, f32 y, f32 z);
void func_00278AB0(void* o);
s32 func_00930110();
s32 func_009306C0(s32 a);
void func_0023ACA0(void* o);
void func_001F8110(void* o);
UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
}
inline void* GetMgr92D5A0() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948B20);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
#define U16_4(o) (*(u16*)((u8*)(o) + 4))
extern "C" s32 func_0092D5A0(O92D5A0* self) {
    if (self->f4 & 1) return 0;
    if (!func_00278A50(self)) return 0;
    if (self->iA6C != -1) return 0;
    if (self->i9D4) {
        UnkVirt_0092D5A0* p = func_001ED790(D_00872F48, 0, 0);
        if (p) {
            Message_MsgIsBoost_ENM_DAY q;
            p->v42(&q);
            if (!q.flag) {
                func_0092CDD0(self, 0.1f, 1.0f);
                M92D5A0 m;
                func_001FA490(&m, self->v24());
                func_001FA090(&m, 0.75f, 0.75f, 0.75f);
                func_002AF780(GetMgr92D5A0(), 5, &m, 0, 1);
                func_00278AB0(self);
                self->f4 |= 1;
            }
        }
        return 0;
    }
    s32 r = func_009306C0(func_00930110());
    self->iA6C = r;
    if (r != -1) {
        func_0023ACA0(self);
        if (self->pA70) {
            delete self->pA70;
            self->pA70 = 0;
        }
        self->pA70 = 0;
        func_001F8110(self);
        func_001620C0(self->vA0C, CO_008D2510_008D3660(D_009454B8[0]), 0.0f);
    }
    return 1;
}
