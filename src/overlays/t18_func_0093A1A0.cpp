#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Q93A1A0 { f32 x, y, z, w; };
struct M93A1A0 { f32 m[16]; };
struct O93A1A0 { u8 pad0[4]; u16 unk4; };
struct CC_0091BD90 { u8 raw[0xA0]; CC_0091BD90(const M93A1A0& m); };
extern "C" void func_001F8BE0(Q93A1A0* q, const CVector_ENM_DAY& v);
extern "C" void func_001FA0A0(M93A1A0* m);
extern "C" void func_001F9E80(M93A1A0* m, const Q93A1A0* q);
extern "C" void func_001F9D70(M93A1A0* m, void* p);
extern "C" void func_00278AB0(O93A1A0* self);
extern "C" void func_0093A1A0(O93A1A0* self, void* pos) {
    Q93A1A0 q;
    func_001F8BE0(&q, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    M93A1A0 m;
    func_001FA0A0(&m);
    func_001F9E80(&m, &q);
    func_001F9D70(&m, pos);
    new CC_0091BD90(m);
    func_00278AB0(self);
    self->unk4 |= 1;
}
