#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct V4_0091B830 { f32 x, y, z, w; };
struct M_0091B830 { f32 m[16]; };
struct O_0091B830 {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0x4D0 - 6];
    u8 u4D0[0x10];
};
struct CC_0091BD90 {
    u8 raw[0xA0];
    CC_0091BD90(M_0091B830* m);
};
extern "C" V4_0091B830 func_001F8BE0(const CVector_ENM_DAY& v);
extern "C" void func_001FA0A0(M_0091B830* m);
extern "C" void func_001F9E80(M_0091B830* m, V4_0091B830* q);
extern "C" void func_001F9D70(M_0091B830* m, void* p);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" s32 func_002C5D30(s32 id, const CVector_ENM_DAY& v, s32 a, s32 b, f32 f);
extern "C" void func_0091B830(O_0091B830* self, void* pos) {
    const V4_0091B830& q = func_001F8BE0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    M_0091B830 m;
    func_001FA0A0(&m);
    func_001F9E80(&m, (V4_0091B830*)&q);
    func_001F9D70(&m, pos);
    new CC_0091BD90(&m);
    func_002C5D30(0xC2DAE, func_001F9D00(self->u4D0), 0, 0, 500.0f);
    self->flags |= 1;
}
