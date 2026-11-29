#include "common.h"
struct M { u8 b[0x40]; };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct V3 { f32 x, y, z; V3(const C_0084A2C0& v) : x(v.x), y(v.y), z(v.z) {} };
struct O {
    u8 p0[0x200]; M m200; M m240; u8 p280[0x2C4 - 0x280]; s32 h2C4; u8 p2C8[0x2D8 - 0x2C8]; s32 u2D8;
    u8 p2DC[0x2EC - 0x2DC]; s32 u2EC; M m2F0; M m330; f32 u370; f32 f374;
};
extern "C" void func_001FA490(M* d, const M* s);
extern "C" M func_001FA500(const M* a, const M* b);
extern "C" C_0084A2C0 func_001F9D00(const M& m);
extern "C" void func_002C5D30(s32 h, const V3& p, s32 a, s32 b, f32 f);
extern "C" void func_002C5C30(s32 h, s32 a, s32 b, s32 c);
extern "C" void func_0048C370(O* o, const M* m, s32 flag, f32 t) {
    o->u2EC = 0;
    func_001FA490(&o->m2F0, &o->m240);
    func_001FA490(&o->m330, m);
    o->u370 = 0.0f;
    o->f374 = t;
    if (flag && !(t <= 0.0f) && o->h2C4 != -1) {
        if (o->u2D8) {
            V3 p(func_001F9D00(func_001FA500(&o->m200, &o->m240)));
            func_002C5D30(o->h2C4, p, 0, 0, 120.0f);
        } else {
            func_002C5C30(o->h2C4, 0, 0, 0);
        }
    }
}
