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
class UnkVirt_00946CC0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(f32 t);
};
extern "C" {
extern void* D_0097EF90[];
extern void* D_0097EF78[];
u8* func_00164070(void* p);
f32 func_001640A0(void* p);
f32 func_001EC4E0(f32 v);
s32 func_00405E90(CVector_ENM_NIGH v, f32 k);
s32 func_00278A50(void* p);
s32 func_002F9560();
s32 func_002F9570();
void func_00942390(void* p);
f32 func_00518920(s32 a);
void func_00941F90(void* p, f32 f);
void func_00941EF0(void* p, f32 f);
CD_008D7720 func_008D6760(void* p);
SpObj func_001620C0(void* p, const CD_008D7720& a, f32 k);
}
inline void Change(u8* o, void* n) {
    CD_008D7720 a = func_008D6760(n);
    SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
}
extern "C" void EnmEggTyphoonNight_CStateAttack_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (func_00405E90(*(CVector_ENM_NIGH*)(o + 0x520), -10.0f)) {
        if (*(s32*)(o + 0xAD0) == 0 && func_00278A50(o)) {
            Change(o, D_0097EF90[0]);
            return;
        }
    }
    if (func_002F9560()) {
        Change(o, D_0097EF78[0]);
        return;
    }
    if (func_002F9570()) {
        Change(o, D_0097EF78[0]);
        return;
    }
    *(f32*)(self + 0x5C) += func_001EC4E0(func_001640A0(self));
    ((UnkVirt_00946CC0*)o)->v49(*(f32*)(self + 0x5C));
    s32 st = *(s32*)(o + 0xA00);
    if (st == 0) {
        if (*(f32*)(o + 0x9C8) < *(f32*)(self + 0x5C)) {
            func_00942390(o);
            if (*(s32*)(o + 0xC68) == 0) {
                Change(o, D_0097EF78[0]);
            }
        }
    } else if (st == 3) {
        if (!(*(f32*)(o + 0x9C8) <= 0.0f) && *(f32*)(o + 0x9C8) < *(f32*)(self + 0x5C)) {
            func_00942390(o);
            Change(o, D_0097EF78[0]);
            return;
        }
        f32 d = func_001EC4E0(func_001640A0(self));
        *(f32*)(o + 0xAE0) += (360.0f / *(f32*)(o + 0xA0C)) * d;
        if (*(f32*)(o + 0xAE0) < 0.0f) {
            *(f32*)(o + 0xAE0) += 360.0f;
        } else if (*(f32*)(o + 0xAE0) > 360.0f) {
            *(f32*)(o + 0xAE0) -= 360.0f;
        }
        func_00941F90(o, (*(f32*)(o + 0xA08) / 2.0f) * func_00518920((s32)(182.04443f * *(f32*)(o + 0xAE0))));
    } else {
        func_00941EF0(o, st == 1 ? *(f32*)(o + 0xA04) : -*(f32*)(o + 0xA04));
    }
}
