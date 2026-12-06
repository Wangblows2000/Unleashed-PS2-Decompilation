#include "common.h"
extern "C" void func_001F9760(void* out, const void* in);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const void* in) { func_001F9760(this, in); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CD_DisplayerBase { char b[0x40]; ~CD_DisplayerBase(); };
class UnkRef0_008FFD70 { public: virtual ~UnkRef0_008FFD70(); };
class UnkRef_008FFD70 : public UnkRef0_008FFD70 { public: u16 u4; s16 u6; };
struct T53G { s8 f; s32 n; };
extern T53G D_008741A0;
extern "C" u8 D_00983640[];
extern "C" u8 D_00983290[];
extern "C" u8 D_00983650[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" s32 func_002AF860(void* m, s32 id);
extern "C" void func_002AFBD0(void* p, s32 id);
extern "C" s32 func_00688688(f32 f);
extern "C" s32 func_00539560(s64 a, s32 b);
extern "C" void func_002C5D30(s32 id, CVector_ENM_NIGH* v, s32 a, s32 b, f32 k);
extern "C" void func_008D7790(void* p);
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, func_002AF400, D_00983650);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
class UnkX_008FFD70 {
public:
    char pad[0x1C];
    virtual ~UnkX_008FFD70();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_008FFD70 { public: char pad[0x28]; virtual void w0(); };
class CD_Enemy : public UnkX_008FFD70, public UnkB2_008FFD70 {
public:
    virtual ~CD_Enemy();
};
struct M5A0B { char pad[0x10]; CVector_ENM_NIGH c10; };
struct M5A0 : M5A0B { char pad2[0x60 - 0x20]; CVector_ENM_NIGH c60; CVector_ENM_NIGH c70; };
class EnmThunderFloatShot : public CD_Enemy {
public:
    char p0[0x590 - 0x4C];
    u8 u590;
    char p1[0x5A0 - 0x591];
    M5A0 m5a0;
    char p2[0x628 - 0x620];
    f32 f628;
    char p3[0x640 - 0x62C];
    UnkRef0_008FFD70* p640;
    UnkRef_008FFD70* p644;
    UnkRef_008FFD70* p648;
    char p4[0x650 - 0x64C];
    CVector_ENM_NIGH m650;
    CD_DisplayerBase m660;
    CVector_ENM_NIGH m6a0, m6b0, m6c0, m6d0, m6e0, m6f0;
    s32 u700;
    virtual ~EnmThunderFloatShot();
};
EnmThunderFloatShot::~EnmThunderFloatShot() {
    CVector_ENM_NIGH t((u8*)this + 0x520);
    func_002C5D30(func_00539560(0x4004000000000000LL, func_00688688(f628)) ? 0x533AE : 0x83DAE, &t, 0, 0, 500.0f);
    if (func_002AF860(GetMgr(), u700)) {
        func_002AFBD0(GetMgr(), u700);
    }
    UnkRef_008FFD70* r = p644;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
        p644 = 0;
    }
    r = p648;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
    }
    if (p640) {
        delete p640;
    }
    if (u590) {
        if (D_008741A0.n > 0) {
            if (--D_008741A0.n == 0) {
                func_008D7790(D_00983640);
                D_008741A0.f = 0;
            }
            u590 = 0;
        }
    }
}
