/* t73: ENM_NIGH 0x008D3040, 1452 bytes. Damage message handler of a night enemy: records the hit, may start a
 * guard reaction at random, selects the damage motion and replies. Field roles TENTATIVE. */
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
extern "C" {
extern u8 D_00972CE0[];
extern char* D_008732BC;
u8 func_00278A50(void* p);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_00406070(void* a, s32 b);
void func_008D5A80(void* p);
s32 func_00680488();
void func_008D4910(void* o, s32 a);
void* func_008D4A50(void* o, s32 a);
void func_008D58B0(void* q, void* o, s32 a);
s32 func_008D35F0(void* o, f32 f);
SPD func_008D6C20(const s32& a, const u8& b, const s32& c);
}
inline s32 Eq1_008D3040(s32 v) { return v == 1; }
extern "C" s32 func_008D3040(u8* self, u8* p) {
    if (self[0xA0D] == 0 || self[0xA1F] == 0) return 0;
    if (!func_00278A50(self) && self[0xA10]) return 0;
    if (self[0xA0C] == 0) return 0;
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self + 0x20, D_00972CE0, 0x876, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (func_00406070(self + 0xA90, info.h.aC)) return 0;
    if (self[0xA16] == 0 || Eq1_008D3040(info.h.a0) || self[0xA1A]) {
        *(Info*)(self + 0x1020) = info;
        func_008D5A80(self + 0x109C);
        if (func_00278A50(self)) {
            if (!Eq1_008D3040(info.h.a0) && !self[0xA1B] && !self[0xA1A]) {
                f32 r = *(f32*)(*(char**)(D_008732BC + 0x40) + 0x54);
                if (*(s32*)(self + 0x9E8) == 1) r = r + 0.3f * r;
                if (self[0xA1E] == 1 && 4.656613e-10f * (f32)func_00680488() < r) {
                    func_008D4910(self, 0xC);
                    self[0xA16] = 1;
                    func_008D0250(self + 0xD40, p + 0x30);
                    return 0;
                }
            }
        }
        if (self[0xA16] && Eq1_008D3040(*(s32*)(self + 0x1020))) {
            void* q = func_008D4A50(self, 3);
            if (q) func_008D58B0(q, self, 1);
        }
        f32 f = (f32)info.h.a8;
        func_008D0250(self + 0xD30, p + 0x20);
        func_008D0250(self + 0xD40, p + 0x30);
        self[0xA12] = func_00278A50(self);
        if (self[0xA1A]) {
            func_008D35F0(self, f);
        } else if (func_008D35F0(self, f)) {
            if (info.h.a4 == 3) {
                func_008D4910(self, 10);
            } else {
                func_008D4910(self, 9);
            }
        } else {
            self[0xA22] = 0;
            func_008D4910(self, 9);
        }
        s32 ka = 1;
        s32 kc = 1;
        u8 kb = func_00278A50(self);
        InvokeTargetByIdWithFileLine(self + 0x20, D_00972CE0, 0x8C6, *(s32*)p, func_008D6C20(ka, kb, kc));
        return 1;
    }
    if (self[0xA16]) {
        func_008D4910(self, 0xC);
        self[0xA16] = 1;
        func_008D0250(self + 0xD40, p + 0x30);
        return 0;
    }
    return 0;
}
