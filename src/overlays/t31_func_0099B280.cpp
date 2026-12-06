#include "common.h"
extern "C" {
extern s32 D_00872B98;
extern void* D_00874480;
extern void* D_00872CE8;
extern f32 D_009A0310[];
void func_001F94C0(void*);
void func_000FE160(void*, void*);
void* func_000FDA10(void*, u32);
void func_000DA1A0(void*, s32);
void func_000DA330(void*, u32, s32, s32);
void func_000DAC00(void*);
}
class CVector_GAIA_2ND { public: f32 x, y, z; CVector_GAIA_2ND() { func_001F94C0(this); } virtual ~CVector_GAIA_2ND() {} };
class CC_TObject { public: s32 x0; u16 x4; char p6[0x1C - 6]; virtual void v0(); CC_TObject(s32 a); };
extern "C" void __construct_array(void* p, void* c, void* d, u32 sz, u32 n);
extern "C" void CVector_Construct3_GAIA_2ND(void*);
extern "C" void CVector_Destruct3_GAIA_2ND(void*, s32);
struct Arr { char b[32 * 0x1D0]; Arr() { __construct_array(this, (void*)CVector_Construct3_GAIA_2ND, (void*)CVector_Destruct3_GAIA_2ND, 0x1D0, 0x20); } };
class CC_000FD090 { public: char b[0x18]; s32 n; char b2[0x2C - 0x1C]; CC_000FD090(); };
class CC_DisplayerBase_2 { public: char b[0x2C]; CC_DisplayerBase_2(); };
class CC_NNTexList { public: char b[0x18]; CC_NNTexList(); };
class CDarkGaiaSecondShotOrb : public CC_TObject {
public:
    Arr arr;
    CC_000FD090 m1;
    CC_DisplayerBase_2 m2;
    CC_NNTexList m3;
    CVector_GAIA_2ND v;
    CDarkGaiaSecondShotOrb(s32 a, void* p);
    virtual void v0();
};
CDarkGaiaSecondShotOrb::CDarkGaiaSecondShotOrb(s32 a, void* p) : CC_TObject(a) {
    x0 = D_00872B98;
    D_00874480 = this;
    if (D_00872CE8) {
        func_000FE160(&m1, p);
        if (m1.n < 32) {
            x4 |= 1;
        } else {
            func_000DA1A0(&m3, 2);
            u32 i = 0;
            goto t2;
        b2:
            func_000DA330(&m3, i, *(s32*)((char*)func_000FDA10(&m1, i + 6) + 0x14), 0);
            i++;
        t2:
            if (i < 2) goto b2;
            func_000DAC00(&m3);
        }
    }
    u32 j = 0;
    goto test;
body:
    D_009A0310[j] = 1.0f - 0.0038f * (f32)(j << 4);
    j++;
test:
    if (j < 16) goto body;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}
