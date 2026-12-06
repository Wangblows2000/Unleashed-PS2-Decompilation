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
struct UnkObjD {};
struct UnkSharedPtrD {
    UnkObjD* px;
    UnkSharedCount pn;
};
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
class CMessage_ENM_DAY {
public:
    s32 a;
    u8 pad4[8];
    CMessage_ENM_DAY() : a(0) {}
    virtual ~CMessage_ENM_DAY() {}
};
class Message_MsgGetGroundInfo_ENM_DAY : public CMessage_ENM_DAY {
public:
    V v;
    s32 c;
    u8 b;
    virtual ~Message_MsgGetGroundInfo_ENM_DAY() {}
};
class V1ED {
public:
    char pad[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50(Message_MsgGetGroundInfo_ENM_DAY* e);
};
struct E_009203E0 { s32 i0; u8 pad4[8]; u16 hC; u8 padE[2]; };
struct L_009203E0 { E_009203E0* data; u32 cnt; };
struct S_009203E0 {
    u8 pad0[0x20];
    u8 m20[0x974];
    s32 i994;
    u8 pad998[0xA80 - 0x998];
    void* pA80;
    u8 padA84[0xC88 - 0xA84];
    s32 iC88;
    u8 padC8C[0x15D4 - 0xC8C];
    s32 i15D4;
    u16 h15D8;
    u8 pad15DA[0x1660 - 0x15DA];
    V v1660;
    V v1670;
    u8 pad1680[0x16B0 - 0x1680];
    V v16B0;
    V v16C0;
    u8 pad16D0[0x10];
    s32 i16E0;
    s32 i16E4;
    f32 f16E8;
    f32 f16EC;
    u8 pad16F0[0x16FC - 0x16F0];
    s32 i16FC;
    s32 i1700;
    s32 i1704;
    u8 pad1708[0x173C - 0x1708];
    L_009203E0* p173C;
    u8 pad1740[0x1798 - 0x1740];
    s32 i1798;
    s32 i179C;
};
extern "C" {
extern void* D_00872F48;
extern u8 D_009449D0[];
f32 func_001F93A0(const V& v);
V func_008CF260(V* d, const V& v);
V func_008D0AE0(const V& a, const V& b);
f32 func_00238420(void* p);
void func_00238480(void* p, V* v);
s32 func_00920030(S_009203E0* s, s32 a, s32 b);
s32 func_001ED750(void* p, s32 a, s32 b);
V1ED* func_001ED790(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
UnkSharedPtrD Message_MsgFinishForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY();
void func_00920F60(S_009203E0* s, s32 a);
void func_00926350(S_009203E0* s, s32 a);
V func_00920F40(S_009203E0* s);
void func_00921BB0(S_009203E0* s, s32 a);
void func_009225B0(S_009203E0* s, s32 a);
f32 SetObjectCharacter_vfunc01(S_009203E0* s);
void func_00921B10(S_009203E0* s, f32 f);
void func_00921910(S_009203E0* s, V a, V b, s32 c, f32 e, s32 d, f32 f);
V func_0091F990(S_009203E0* s, V a, V b);
}
static inline s32 DegToAng(f32 d) { return (s32)(182.044449f * d); }
static inline E_009203E0* GetE(S_009203E0* s, u32 n) {
    if (s->i179C < s->i1798) {
        if (n < s->p173C[s->i179C].cnt) return &s->p173C[s->i179C].data[n];
    }
    return 0;
}
extern "C" void func_009203E0(S_009203E0* s) {
    switch (s->i1700) {
    case 0: {
        s32 n = func_00920030(s, 5, (s32)func_00238420(s->pA80));
        if (n < 0) return;
        InvokeTargetByIdWithFileLine(s->m20, D_009449D0, 0x4E0, func_001ED750(D_00872F48, 0, 0), Message_MsgFinishForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY());
        func_00920F60(s, 0);
        if (s->i994 == 4) func_00926350(s, 3);
        E_009203E0* e = GetE(s, n);
        e->i0 = 0;
        s->h15D8 = e->hC;
        s->i1704 = 10;
        s->i1700++;
        break;
    }
    case 1: {
        V a;
        func_00238480(s->pA80, &a);
        if (func_00920F40(s).y - a.y >= 4.0f) {
            InvokeTargetByIdWithFileLine(s->m20, D_009449D0, 0x4F8, func_001ED750(D_00872F48, 0, 0), Message_MsgFinishForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY());
            func_00921BB0(s, 0);
            func_009225B0(s, 1);
            if (s->iC88 != 0) {
                func_00921B10(s, 20.0f * SetObjectCharacter_vfunc01(s));
                s->i1700 = 4;
            } else {
                func_00921910(s, V(0.0f, 1.0f, -2.0f), V(0.0f, 0.0f, 0.0f), 0, (f32)(u32)s->h15D8 * SetObjectCharacter_vfunc01(s) / 5.0f, 0, 1.0f);
                if (s->i994 == 3 || s->i994 == 4) {
                    s->i15D4 = 0;
                    func_00926350(s, 8);
                }
                s->i1700++;
            }
        } else if (--s->i1704 <= 0) {
            if (func_00920F40(s).y >= a.y) {
                s->i16FC = 1;
                s->i1704 = 10;
            }
        }
        break;
    }
    case 2:
        if (s->f16EC < s->f16E8) {
            V a;
            func_00238480(s->pA80, &a);
            V dir = func_0091F990(s, func_008D0AE0(func_00920F40(s), a), V(0.0f, 1.0f, 0.0f));
            func_00921910(s, V(0.0f, 1.0f, -4.0f), V(0.0f, 0.0f, 0.0f), 0xE38, (f32)(u32)s->h15D8 * SetObjectCharacter_vfunc01(s) / 5.0f,
                          DegToAng(dir.x > 0.0f ? -179.0f : 179.0f),
                          func_001F93A0(V(0.0f, 1.0f, -4.0f)) / func_001F93A0(func_008D0AE0(s->v1660, s->v1670)));
            s->i1700++;
        } else {
            s->v16B0.y = V(0.0f, 1.0f, -2.0f).y;
            s->v16C0.y = V(0.0f, 0.0f, 0.0f).y;
            V p(s->v16B0);
            V q(s->v16C0);
            f32 m = s->f16EC > s->f16E8 ? s->f16E8 : s->f16EC;
            func_00921910(s, V(0.0f, 1.0f, -2.0f), V(0.0f, 0.0f, 0.0f), 0, s->f16EC, 0, 1.0f);
            func_008CF260(&s->v16B0, p);
            func_008CF260(&s->v16C0, q);
            s->f16E8 = m;
        }
        break;
    case 3:
        if (s->f16EC > s->f16E8) {
            s->v16B0.y = V(0.0f, 1.0f, -2.0f).y;
            s->v16C0.y = 0.0f;
            V p(s->v16B0);
            V q(s->v16C0);
            f32 m = s->f16E8;
            func_00921910(s, s->v16B0, V(0.0f, 0.0f, 0.0f), s->i16E0, s->f16EC, s->i16E4,
                          func_001F93A0(V(0.0f, 1.0f, -4.0f)) / func_001F93A0(func_008D0AE0(s->v1660, s->v1670)));
            func_008CF260(&s->v16B0, p);
            func_008CF260(&s->v16C0, q);
            s->f16E8 = m;
        } else {
            func_00921910(s, s->v1660, s->v1670, 0xAAA, s->f16EC, 0, 1.0f);
            s->i1700++;
        }
    case 4: {
        V a;
        func_00238480(s->pA80, &a);
        if (func_00920F40(s).y - a.y <= 3.0f) {
            if (s->iC88 == 0) {
                func_00921910(s, s->v1660, s->v1670, -0x71C, 30.0f * SetObjectCharacter_vfunc01(s), 0, 1.0f);
            }
            func_00920F60(s, 1);
            s->i16FC = 1;
            s->i1700++;
        }
        break;
    }
    case 5: {
        Message_MsgGetGroundInfo_ENM_DAY ev;
        func_001ED790(D_00872F48, 0, 0)->v50(&ev);
        if (ev.b) {
            func_009225B0(s, 0);
            func_00921B10(s, 20.0f * SetObjectCharacter_vfunc01(s));
            s->i1700 = 0;
        }
        break;
    }
    }
}
