#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" f32 fabsf(f32);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct S91 { char pad[0x114]; void* m114; char p1[0x130 - 0x118]; V m130; char p2[0x250 - 0x140]; V m250; char p3[0x37C - 0x260]; void* m37C; char p4[0x464 - 0x380]; u8 m464; char p5[0x5F8 - 0x465]; s32 m5F8; };
extern "C" f32 D_00872E4C;
extern "C" int func_001788D0(void* p, int id);
extern "C" f32 func_001F9300(const V* a, const V* b);
extern "C" int func_00167510(void* t, void** a, f32* b, int id);
extern "C" f32 func_00167660(void* a);
extern "C" V func_00189010(S91* s);
extern "C" V func_0016F6D0(const V* b, f32 f);
extern "C" void func_001F92E0(V* a, const V* b);
extern "C" V func_000DB420(V* self, const V& o);
extern "C" bool func_00191B60(S91* s, V* in) {
    void* p1;
    f32 q1;
    void* p2;
    f32 q2;
    if (func_001788D0(s->m37C, 0x36) && s->m5F8 == 0) {
    V a(*in);
    V b(s->m250);
    f32 ang = func_001F9300(&b, &a);
    f32 lim;
    if (func_00167510(s->m114, &p1, &q1, 0x75)) lim = q1 * func_00167660(p1); else lim = D_00872E4C;
    bool far = fabsf(func_001F9300(&func_00189010(s), &a)) > lim;
    if (far) {
    func_001F92E0(&a, &func_0016F6D0(&b, -ang));
    f32 l2;
    if (func_00167510(s->m114, &p2, &q2, 0x74)) l2 = q2 * func_00167660(p2); else l2 = D_00872E4C;
    func_001F92E0(&a, &func_0016F6D0(&b, l2));
    func_000DB420(in, a);
    func_000DB420(&s->m130, a);
    s->m464 = 1;
    s->m5F8++;
    return true;
    }
    }
    s->m5F8 = 0;
    return false;
}
