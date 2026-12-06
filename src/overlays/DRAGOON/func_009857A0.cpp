#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() { func_001F94C0(this); } virtual ~CVector_DRAGOON() {} };
struct Q { u8 b[0x40]; };
template <class T> static inline T* addr(const T& r) { return (T*)&r; }
struct S { u8 p[0x520]; u8 u520[0x10]; u8 u530[0x10]; u8 p2[0x1040 - 0x540]; u8 u1040[0x10]; };
extern u8 D_007C2DE0[];
extern "C" CVector_DRAGOON func_009858E0(const CVector_DRAGOON&, void*);
extern "C" CVector_DRAGOON func_009858F0(void*, s32);
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" void func_001FA490(Q*, void*);
extern "C" void func_001F9E80(Q*, void*);
extern "C" CVector_DRAGOON func_001F9C80(const Q&);
extern "C" void func_00278C80(S*, CVector_DRAGOON*, const CVector_DRAGOON*, f32, f32, f32);
extern "C" void func_009857A0(S* s, s32 x) {
    CVector_DRAGOON a;
    func_00985890(a, func_009858E0(func_009858F0(s->u1040, x), s->u520));
    a.y = 0.0f;
    Q d;
    func_001FA490(&d, D_007C2DE0);
    func_001F9E80(&d, s->u530);
    func_00278C80(s, &a, addr(func_001F9C80(d)), 0.3f, 4.0f, 10.0f);
}
