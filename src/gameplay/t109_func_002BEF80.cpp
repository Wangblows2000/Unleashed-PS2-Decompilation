#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct S2B { char pad[0x130]; char m130[0x24]; f32 m154; char p2[8]; f32 m160; f32 m164; f32 m168; };
extern "C" f32 D_008716C8;
extern "C" f32 D_008716CC;
extern "C" V func_001DA7A0(const void* a, const V* b);
extern "C" V func_0016F6D0(const V* v, f32 f);
extern "C" V func_000ED300(const void* a, const V* b);
extern "C" V func_000DB420(V* self, const V& o);
static inline void adj(V* v, S2B* s) {
    f32 k2 = D_008716C8;
    f32 k3 = D_008716CC;
    v->y = s->m154 + k2;
    v->x = v->x + k3 * s->m160;
    v->z = v->z + k3 * s->m168;
}
extern "C" void func_002BEF80(S2B* s, V* a, V* b, V* c, V* d) {
    V side = func_001DA7A0(&s->m160, &V(0.0f, 1.0f, 0.0f));
    func_000DB420(a, func_000ED300(s->m130, &func_0016F6D0(&side, 0.39999998f)));
    adj(a, s);
    func_000DB420(b, func_000ED300(s->m130, &func_0016F6D0(&side, -0.39999998f)));
    adj(b, s);
    func_000DB420(c, side);
    func_000DB420(d, func_0016F6D0(&side, -1.0f));
}
