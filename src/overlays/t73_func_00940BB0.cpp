/* t73: ENM_NIGH 0x00940BB0, 1560 bytes. Damage message handler of a night enemy: records the hit info, picks a
 * reaction (named motion via helper), sets the hit sound, and replies. Field roles TENTATIVE. */
#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" CVector_ENM_NIGH func_008D0250(void* d, const void* s);
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) add(); }
    void add() { ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SPD {
    void* px;
    SC pn;
};
struct SP {
    void* px;
    SC pn;
    SP(const SPD& r) : px(r.px), pn(r.pn) {}
};
struct F2 { f32 a, b; };
struct InfoH {
    s32 a0, a4, a8, aC;
    s8 b0; u8 b1, b2, b3, b4, b5; s8 b6; u8 b7;
    F2 f18;
};
struct Info {
    InfoH h;
    CVector_ENM_NIGH v;
    Info& operator=(const Info& o) {
        h = o.h;
        func_008D0250(&v, &o.v);
        return *this;
    }
};
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(const void* a); ~CO_008D6760_008D7720(); };
class UnkVirt_00940BB0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void* v9();
};
struct SPV_00940BB0 {
    UnkVirt_00940BB0* px;
    SC pn;
};
extern "C" {
extern u8 D_0097E870[];
extern char D_0097E890[];
extern char D_0097E898[];
u8 func_00278A50(void* p);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
u8 func_00278870(void* p, f32 f);
void func_00943280(void* o, s32 id, s32 f, s32 h);
void func_009419B0(void* o, f32 f);
SPD func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
SPV_00940BB0 func_001640C0(void* p);
CO_008D6760_008D7720 func_00943FE0(void* v);
s32 func_008D7460(const CO_008D6760_008D7720& a, const char* s);
void func_00942390(void* o);
SPD func_00943B10(const s32& a);
}
extern "C" s32 func_00940BB0(u8* self, u8* p) {
    if (!func_00278A50(self)) {
        if (*(s32*)(self + 0xC30)) func_00943280(self, 0x63EAE, 0, -1);
        return 0;
    }
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097E870, 0x3E1, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (*(s32*)(self + 0xAFC) == info.h.aC) return 0;
    *(Info*)(self + 0xAF0) = info;
    func_008D0250(self + 0xB20, p + 0x20);
    func_008D0250(self + 0xB30, p + 0x30);
    if (*(s32*)(self + 0xC30) || *(s32*)(self + 0xC38)) {
        func_009419B0(self, (f32)*(s32*)(p + 0x14));
    } else if (func_00278870(self, (f32)*(s32*)(self + 0xAF8))) {
        func_001620C0(self + 0xA20, CO_008D6760_008D7720(D_0097E890), 0.0f);
    } else {
        CO_008D6760_008D7720 name = func_00943FE0(func_001640C0(self + 0xA20).px->v9());
        if (func_008D7460(name, D_0097E898)) {
            func_001620C0(self + 0xA20, CO_008D6760_008D7720(D_0097E898), 0.0f);
        }
    }
    func_00942390(self);
    if (func_00278A50(self)) {
        switch (*(s32*)(self + 0xAF4)) {
        case 0:
            func_00943280(self, 0x53EAE, 0, -1);
            break;
        case 1:
            func_00943280(self, 0x63EAE, 0, -1);
            break;
        case 2:
            func_00943280(self, 0x63EAE, 0, -1);
            break;
        case 3:
            func_00943280(self, 0x63EAE, 0, -1);
            break;
        case 4:
            func_00943280(self, 0x63EAE, 0, -1);
            break;
        }
    } else {
        func_00943280(self, 0xB3EAE, 0, -1);
    }
    s32 k = 1;
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097E870, 0x429, *(s32*)p, func_00943B10(k));
    return 1;
}
