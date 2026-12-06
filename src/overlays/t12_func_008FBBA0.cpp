/* t12: ENM_NIGH 0x008FBBA0, 316 bytes. Late update while active: refresh sub-systems, pose the model from the chosen matrix, and when grounded steer the shadow/marker at +0xA98 to a point above the body; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_008FBBA0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
void func_000D9530(void* p);
void func_00388EE0(void* p);
M40 func_008E0260(UnkVirt_008FBBA0* self);
s32 func_0039CC40(void* p);
void func_000D98A0(M40* m, void* a, void* b, u32 c, s32 d, s32 e);
void func_002F39F0(void* p);
f32 func_00278A40(UnkVirt_008FBBA0* self);
u8* func_002EEE00();
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_0041BD50(void* p, const CVector_ENM_NIGH* v, f32 a, f32 b);
}
extern "C" void EnmThunderFloat_vfunc05_ENM_NIGH(UnkVirt_008FBBA0* self) {
    u8* s = (u8*)self;
    if (*(s32*)(s + 0xBC0) != 0 && *(s32*)(s + 0xBC4) != 0) {
        func_000D9530(s + 0x4B0);
        func_00388EE0(s + 0xC6C);
        M40 m = func_008E0260(self);
        if (func_0039CC40(*(void**)(s + 0x594)) == 1) m = self->v24();
        func_000D98A0(&m, *(void**)(s + 0x598), *(void**)(s + 0x594), 0x80000000, 0, 1);
        if (*(s32*)(s + 0xBC8) != 0) func_002F39F0(*(void**)(s + 0xA2C));
        if (*(s32*)(s + 0xA1C) == 0) {
            f32 a = func_00278A40(self);
            f32 b = *(f32*)(func_002EEE00() + 0x28);
            CVector_ENM_NIGH off(0.0f, 1.5f * *(f32*)(s + 0x9DC), 0.0f);
            CVector_ENM_NIGH p = func_008D1D10(*(CVector_ENM_NIGH*)(s + 0x520), off);
            func_0041BD50(s + 0xA98, &p, a, b);
        }
    }
}
