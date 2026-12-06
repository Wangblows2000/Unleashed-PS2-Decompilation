#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() {}
    CVector_LANCER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_LANCER() {}
};
struct Q { u8 b[0x40]; };
struct M { u8 u0[0x594]; s32 u594; };
struct O { u8 u0[0x4D0]; Q u4D0; u8 p[0x594 - 0x510]; s32 u594; };
extern "C" void func_001FA490(Q*, void*);
extern "C" void func_001F94C0(CVector_LANCER*);
extern "C" void func_0039CCF0(s32, void*, Q*, s32);
extern "C" CVector_LANCER func_001F9D00(const CVector_LANCER&);
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_001F9D70(Q*, CVector_LANCER*);
extern "C" Q func_001FA500(Q*, Q*);
template <class T> static inline T* addr(const T& r) { return (T*)&r; }
extern u8 D_007C2DE0[];
extern u8 D_0099D4D8[];
extern u8 D_0099D508[];
extern "C" s32 func_00988040(Q* out, O* s, s32 flag) {
    Q q;
    func_001FA490(&q, D_007C2DE0);
    CVector_LANCER t;
    func_001F94C0(&t);
    func_0039CCF0(s->u594, flag ? D_0099D4D8 : D_0099D508, &q, 0);
    func_00985EE0(t, func_001F9D00(*(CVector_LANCER*)&q));
    t.z = t.z + (-3.2f);
    t.y = 0.0f;
    func_001FA490(&q, D_007C2DE0);
    func_001F9D70(&q, &t);
    func_001FA490(&q, addr(func_001FA500(&s->u4D0, &q)));
    func_001FA490(out, &q);
    return 0;
}
