/* t10: ENM_NIGH 0x008E5910, 316 bytes. While held and active: update two sub-objects, build a transform (from a helper, or from a virtual getter in mode 1) and apply it to a model, optionally refresh an effect, then (when not suppressed) move an attached object toward a point above the owner using two speed values; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
struct M { char b[0x40]; };
class UnkVirt_008E5910 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
typedef UnkVirt_008E5910 O;
extern "C" void func_000D9530(void* p);
extern "C" void func_00388EE0(void* p);
extern "C" void func_008E0260(M* m, O* o);
extern "C" s32 func_0039CC40(s32 h);
extern "C" void func_001FA490(M* m, void* p);
extern "C" void func_000D98A0(M* m, s32 a, s32 b, u32 c, s32 d, s32 e);
extern "C" void func_002F39F0(s32 h);
extern "C" f32 func_00278A40(O* o);
extern "C" u8* func_002EEC50();
extern "C" CVector_ENM_NIGH func_008D1D10(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_0041BD50(void* p, const CVector_ENM_NIGH& v, f32 a, f32 b);
extern "C" void EnmDarkFloatCannon_vfunc05_ENM_NIGH(O* o) {
    u8* p = (u8*)o;
    if (*(s32*)(p + 0xBC0) == 0) return;
    if (*(s32*)(p + 0xBC4) == 0) return;
    func_000D9530(p + 0x4B0);
    func_00388EE0(p + 0xC6C);
    M m;
    func_008E0260(&m, o);
    if (func_0039CC40(*(s32*)(p + 0x594)) == 1) {
        func_001FA490(&m, o->v24());
    }
    func_000D98A0(&m, *(s32*)(p + 0x598), *(s32*)(p + 0x594), 0x80000000, 0, 1);
    if (*(s32*)(p + 0xBC8) != 0) {
        func_002F39F0(*(s32*)(p + 0xA2C));
    }
    if (*(s32*)(p + 0xA1C) == 0) {
        f32 a = func_00278A40(o);
        f32 b = *(f32*)(func_002EEC50() + 0x28);
        func_0041BD50(p + 0xA98, func_008D1D10(p + 0x520, CVector_ENM_NIGH(0.0f, 1.5f * *(f32*)(p + 0x9DC), 0.0f)), a, b);
    }
}
