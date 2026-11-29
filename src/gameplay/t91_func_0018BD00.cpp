#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct S { char pad[0x114]; void* res; char pad2[0x37C - 0x118]; void* st; char pad3[0x640 - 0x380]; char p640[0x10]; };
extern "C" s32 func_001788D0(void* p, s32 k);
extern "C" s32 func_00167510(void* p, void** h, f32* sc, s32 k);
extern "C" f32 func_00167660(void* h);
extern "C" f32 func_0067AFC8(f32 x);
extern "C" f32 func_001F9300(const V& a, const V& b);
extern "C" f32 D_00872E4C;
extern "C" V func_001835D0(S* s);
extern "C" V func_001F93C0(const void* p);
extern "C" V func_0016FF70(const V& v);
inline bool outside(S* s, const V& a, const V& b) {
    void* h;
    f32 sc;
    f32 v;
    if (func_00167510(s->res, &h, &sc, 1)) {
        v = sc * func_00167660(h);
    } else {
        v = D_00872E4C;
    }
    f32 c = func_0067AFC8(v);
    if (func_001F9300(a, b) > c) return true;
    return false;
}
extern "C" bool func_0018BD00(S* s, const V& pos) {
    if (func_001788D0(s->st, 15)) return true;
    if (outside(s, func_001835D0(s), pos) || outside(s, func_001F93C0(s->p640), func_0016FF70(pos))) return true;
    return false;
}
