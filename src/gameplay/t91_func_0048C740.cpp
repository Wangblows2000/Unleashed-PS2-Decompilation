#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct Q { f32 x, y, z, w; Q(const Q& o); };
struct M { f32 m[16]; M(const M& o); };
struct S { char pad[0x2EC]; s32 f2EC; char m2F0[0x40]; char m330[0x40]; f32 f370; f32 f374; };
extern "C" void func_001FA490(M* d, const void* s);
extern "C" Q func_001F8B90(const void* m);
extern "C" Q func_001F8A70(const Q& a, const Q& b, f32 t);
extern "C" V func_001F9D00(const void* m);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" V func_0016F6D0(const V& a, f32 f);
extern "C" V func_0016F6F0(const V& a, f32 f);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" M func_001F8A30(const Q& q);
extern "C" void func_001F9D70(M* m, const V& v);
extern "C" void func_0048C740(S* s, M* out) {
    f32 a = s->f374;
    f32 t = s->f370;
    if (!(t < a)) {
        func_001FA490(out, s->m330);
        s->f2EC = -1;
        return;
    }
    Q q = func_001F8A70(func_001F8B90(s->m2F0), func_001F8B90(s->m330), t / a);
    V d = func_000ED300(func_0016F6F0(func_0016F6D0(func_000ED2F0(func_001F9D00(s->m330), func_001F9D00(s->m2F0)), s->f370), s->f374), func_001F9D00(s->m2F0));
    func_001FA490(out, &func_001F8A30(q));
    func_001F9D70(out, d);
}
