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
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct SPB : UnkSharedPtr { SPB(const SpObj& r) : UnkSharedPtr(r.px, r.pn) {} };
class CVector_LANCER {
public:
    f32 x, y, z;
    virtual ~CVector_LANCER() {}
};
struct CO_00993B40_009968C0 { u32 unk0, unk4, unk8; CO_00993B40_009968C0(const char* a); ~CO_00993B40_009968C0(); };
struct P994 { u8 p[0x74]; f32 f74; u8 p78[0xA0 - 0x78]; s32 uA0; };
struct P1100 { u8 p[0x10]; s32 u10; };
struct O {
    u8 p0[0x20]; u8 u20[0x994 - 0x20]; P994* p994; u8 p998[0x9E4 - 0x998]; s32 u9E4; u8 p9E8[4]; s32 u9EC;
    u8 p9F0[0xA60 - 0x9F0]; u8 uA60[0xAD0 - 0xA60]; CVector_LANCER vAD0; s32 uAE0; u8 pAE4[0xB60 - 0xAE4]; s32 uB60;
    u8 pB64[0xCF0 - 0xB64]; f32 fCF0; f32 fCF4; f32 fCF8; u8 pCFC[0xF80 - 0xCFC]; u8 uF80[0x1100 - 0xF80]; P1100* p1100;
};
extern "C" const CVector_LANCER D_007C2DD0;
extern "C" void* D_00872F48;
extern "C" char D_0099D460[];
extern "C" const char* D_0099D030[];
extern "C" CVector_LANCER func_00985EE0(CVector_LANCER*, const CVector_LANCER&);
extern "C" void func_00447C80(P994*);
extern "C" SpObj func_00994060(void*);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, SPB sp);
extern "C" void func_00986DC0(O*, s32);
extern "C" s32 func_00278A50(O*);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00993B40_009968C0& a, f32 f);
extern "C" void func_00988690(O* s) {
    func_00985EE0(&s->vAD0, D_007C2DD0);
    func_00447C80(s->p994);
    s->p994->uA0 = 0;
    s->p994->f74 = 60.0f;
    InvokeTargetByIdWithFileLine(s->u20, D_0099D460, 0x742, func_001ED750(D_00872F48, 0, 0), func_00994060(s->uF80));
    s->uAE0 = 0;
    func_00985EE0(&s->vAD0, D_007C2DD0);
    s->fCF0 = 0.0f;
    s->fCF4 = 0.0f;
    s->fCF8 = -5.0f;
    s->u9E4 = 0;
    func_00986DC0(s, 0);
    if (func_00278A50(s)) {
        func_001620C0(s->uA60, CO_00993B40_009968C0(D_0099D030[0]), 0.0f);
        if (s->p1100) s->p1100->u10 = 0;
    }
    if (s->uB60) {
        if (++s->u9EC > 3) s->u9EC = 3;
    }
    s->uB60 = 0;
}
