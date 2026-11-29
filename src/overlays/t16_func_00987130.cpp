#include "common.h"
extern "C" void func_001F94C0(void* d);
class C_0086BA78 {
public:
    f32 x, y, z;
    C_0086BA78() { func_001F94C0(this); }
    virtual ~C_0086BA78() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" C_0086BA78 func_00984D00(const C_0086BA78& a, s32 b);
extern "C" C_0086BA78 func_00984D10(const C_0086BA78& a, const C_0086BA78& b);
extern "C" C_0086BA78 func_00984190(C_0086BA78& a, const C_0086BA78& b);
extern "C" void func_00278C80(void* s, C_0086BA78* v, C_0086BA78* w, f32 a, f32 b, f32 c);
extern "C" void func_001F9E80(M* m, const void* q);
extern "C" C_0086BA78 func_001F9C80(const M& m);
struct T16O7130 {
    u8 pad[0x520]; C_0086BA78 u520; u8 u530[0xB50 - 0x530]; C_0086BA78 ub50;
    u8 pad2[0xCC0 - 0xB60]; C_0086BA78 ucc0;
};
extern "C" void func_00987130(T16O7130* s, s32 k, f32 a, f32 b, f32 c) {
    C_0086BA78 v;
    func_00984190(v, func_00984D10(func_00984D00(s->ub50, k), s->u520));
    v.y = 0.0f;
    func_00278C80(s, &v, &s->ucc0, a, b, c);
    M m(D_007C2DE0);
    func_001F9E80(&m, s->u530);
    func_00984190(s->ucc0, func_001F9C80(m));
}
