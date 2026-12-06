#include "common.h"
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
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SpObj { void* px; SC pn; };
class CD_008D7720 { public: CD_008D7720(const CD_008D7720&); ~CD_008D7720(); char pad[0xC]; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
extern "C" {
extern void* D_0097EF90[];
extern void* D_0097EFF0[];
extern void* D_0097EFC0[];
u8* func_00164070(void* p);
f32 func_001640A0(void* p);
f32 func_001EC4E0(f32 v);
s32 func_00405E90(CVector_ENM_NIGH v, f32 k);
s32 func_00278A50(void* p);
s32 func_00278880(void* p, f32 k);
s32 func_009428D0(void* p, f32 k);
s32 func_002F9560();
s32 func_002F9570();
CD_008D7720 func_008D6760(void* p);
SpObj func_001620C0(void* p, const CD_008D7720& a, f32 k);
}
inline void Change(u8* o, void* n) {
    CD_008D7720 a = func_008D6760(n);
    SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
}
extern "C" void EnmEggTyphoonNight_CStateIdle_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (func_00405E90(*(CVector_ENM_NIGH*)(o + 0x520), -10.0f)) {
        if (*(s32*)(o + 0xAD0) == 0 && func_00278A50(o)) {
            Change(o, D_0097EF90[0]);
            return;
        }
    }
    if (*(s32*)(o + 0xA00) != 0 && func_002F9570()) return;
    if (func_002F9560()) return;
    s32 st = *(s32*)(o + 0xA00);
    if (st != 0 && st != 3 && !func_002F9570()) {
        Change(o, D_0097EFF0[0]);
        return;
    }
    *(f32*)(self + 0x5C) += func_001EC4E0(func_001640A0(self));
    st = *(s32*)(o + 0xA00);
    if (st == 0) {
        if (func_00278880(o, *(f32*)(o + 0x9D4))) {
            if (func_009428D0(o, *(f32*)(o + 0x9E0))) {
                if (*(f32*)(o + 0xA7C) <= 0.0f && !func_002F9570()) {
                    Change(o, D_0097EFF0[0]);
                }
            } else {
                Change(o, D_0097EFC0[0]);
            }
        }
    } else if (st == 3) {
        if (*(f32*)(o + 0xA7C) <= 0.0f) {
            Change(o, D_0097EFF0[0]);
        }
    }
}
