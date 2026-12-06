/* t10: ENM_NIGH 0x008F0840, 304 bytes. While active: update two sub-objects, apply the transform from a virtual getter to a model, optionally refresh an effect, then move an attached object toward a point above the owner with a speed chosen by mode; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
struct M { char b[0x40]; };
class UnkVirt_008F0840 {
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
typedef UnkVirt_008F0840 O;
extern "C" void func_000D9530(void* p);
extern "C" void func_00388EE0(void* p);
extern "C" void func_001FA490(M* m, void* p);
extern "C" void func_000D98A0(M* m, s32 a, s32 b, u32 c, s32 d, s32 e);
extern "C" void func_002F39F0(s32 h);
extern "C" f32 func_00278A40(O* o);
extern "C" u8* func_002EE230();
extern "C" CVector_ENM_NIGH func_008D1D10(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_0041BD50(void* p, const CVector_ENM_NIGH& v, f32 a, f32 b);
extern "C" void EnmKillerBee_vfunc05_ENM_NIGH(O* o) {
    u8* p = (u8*)o;
    if (*(s32*)(p + 0xA20) == 0) return;
    if (*(s32*)(p + 0xA28) == 0) return;
    func_000D9530(p + 0x4B0);
    func_00388EE0(p + 0xC80);
    M m;
    func_001FA490(&m, o->v24());
    func_000D98A0(&m, *(s32*)(p + 0x598), *(s32*)(p + 0x594), 0x80000000, 0, 1);
    if (*(s32*)(p + 0xA38) != 0) {
        func_002F39F0(*(s32*)(p + 0xA08));
    }
    f32 a = func_00278A40(o);
    f32 b;
    if (*(s32*)(p + 0xA00) == 0) {
        b = *(f32*)(func_002EE230() + 0x24);
    } else {
        b = *(f32*)(func_002EE230() + 0x28);
    }
    func_0041BD50(p + 0xBD0, func_008D1D10(p + 0x520, CVector_ENM_NIGH(0.0f, 1.5f * *(f32*)(p + 0x9D4), 0.0f)), a, b);
}
