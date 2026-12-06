#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_00985540(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class boost_detail_sp_counted_base_GAIA_2ND {
public:
    long use; long weak;
    boost_detail_sp_counted_base_GAIA_2ND() { use = 1; weak = 1; }
    virtual ~boost_detail_sp_counted_base_GAIA_2ND() {}
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
class std_exception_GAIA_2ND { public: virtual ~std_exception_GAIA_2ND() {} };
class std_bad_alloc_GAIA_2ND : public std_exception_GAIA_2ND { public: virtual ~std_bad_alloc_GAIA_2ND() { func_000D15C0(this); } };
class CDarkGaiaSecondCamCngBase { public: virtual ~CDarkGaiaSecondCamCngBase() {} };
class C_0086F050 : public CDarkGaiaSecondCamCngBase { public: virtual ~C_0086F050() {} };
class CC_00996A70 { public: CC_00996A70(); virtual ~CC_00996A70(); };
class VB_009897D0 { public: virtual ~VB_009897D0(); };
class CC_00997270 : public VB_009897D0 { public: u32 a; CC_00997270(); virtual ~CC_00997270(); };
class CC_00997830 : public VB_009897D0 { public: u32 a[7]; CC_00997830(); virtual ~CC_00997830(); };
class CC_00997ED0 { public: CC_00997ED0(); virtual ~CC_00997ED0(); };
class CC_009981E0 { public: CC_009981E0(); virtual ~CC_009981E0(); };
class CC_009983D0 { public: CC_009983D0(); virtual ~CC_009983D0(); };
#define IMPL(C, T) class C : public boost_detail_sp_counted_base_GAIA_2ND { public: T* p; C(T* q) { p = q; } virtual ~C() {} };
IMPL(boost_detail_sp_counted_impl_p_CEmptyCam, C_0086F050)
IMPL(boost_detail_sp_counted_impl_p_CSSonicFlyCam, CC_00996A70)
IMPL(boost_detail_sp_counted_impl_p_CSSonicFlyAtkStartCam, CC_00997270)
IMPL(C_0086EF00, CC_00997830)
IMPL(C_0086EEE0, CC_00997ED0)
IMPL(boost_detail_sp_counted_impl_p_CDarkGaiaSecondOpenEyeCam, CC_009981E0)
IMPL(boost_detail_sp_counted_impl_p_CDarkGaiaSecondRockHitCam, CC_009983D0)
struct SC_009897D0 {
    boost_detail_sp_counted_base_GAIA_2ND* c;
    template<class T, class I> SC_009897D0(T* q, I*) : c(0) {
        c = new I(q);
        if (!c) { delete q; std_bad_alloc_GAIA_2ND e; }
    }
    ~SC_009897D0() { if (c) c->release(); }
};
struct SP_009897D0 {
    void* p; SC_009897D0 pn;
    template<class T, class I> SP_009897D0(T* q, I* d) : p(q), pn(q, d) {
        func_00985540(&pn, q, q);
    }
};
class O_009897D0;
class A90_009897D0 {
public:
    virtual void a0(); virtual void a1(O_009897D0*); virtual void a2(); virtual void a3(O_009897D0*); virtual s32 a4();
};
class O_009897D0 {
public:
    u8 p0[0xA90]; A90_009897D0* px; boost_detail_sp_counted_base_GAIA_2ND* pn;
    void set(const SP_009897D0& r) {
        px = (A90_009897D0*)r.p;
        boost_detail_sp_counted_base_GAIA_2ND* t = r.pn.c;
        if (t != pn) {
            if (t) ++t->use;
            if (pn) pn->release();
            pn = t;
        }
    }
};
#define MAKE(T, I) { SP_009897D0 sp(new T, (I*)0); o->set(sp); }
extern "C" void func_009897D0(O_009897D0* o, s32 s) {
    if (o->px->a4() == s) return;
    o->px->a3(o);
    switch (s) {
    case 0: MAKE(C_0086F050, boost_detail_sp_counted_impl_p_CEmptyCam) break;
    case 1: MAKE(CC_00996A70, boost_detail_sp_counted_impl_p_CSSonicFlyCam) break;
    case 2: MAKE(CC_00997270, boost_detail_sp_counted_impl_p_CSSonicFlyAtkStartCam) break;
    case 3: MAKE(CC_00997830, C_0086EF00) break;
    case 4: MAKE(CC_00997ED0, C_0086EEE0) break;
    case 5: MAKE(CC_009981E0, boost_detail_sp_counted_impl_p_CDarkGaiaSecondOpenEyeCam) break;
    case 6: MAKE(CC_009983D0, boost_detail_sp_counted_impl_p_CDarkGaiaSecondRockHitCam) break;
    }
    o->px->a1(o);
}
