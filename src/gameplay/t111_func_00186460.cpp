#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
class CC_001F93C0 : public C_0084A2C0 { public: CC_001F93C0(const C_0084A2C0& o); };
inline const V& cr(const V& x) { return x; }
struct Msg { char pad[0x20]; s32 f20; };
struct Self {
    char pad[0x114]; void* f114;
    char pad118[8]; char f120[0x284 - 0x120]; u8 b284;
    char pad285[0x2E0 - 0x285]; char f2E0[0x10]; char f2F0[0x10]; f32 f300; char pad304[4]; s32 f308;
    char pad30C[0x37C - 0x30C]; void* f37C;
};
extern "C" {
extern f32 D_00872E4C;
extern f32 D_008700EC;
s32 func_001788D0(void*, s32);
s32 func_00178630(void*, s32);
void func_00178640(void*, s32);
f32 func_001F9300(V*, V*);
f32 func_001F93A0(V*);
V func_0016E680(Self*);
s32 func_00167510(void* p, s32* id, f32* f, s32 n);
f32 func_00167660(s32 id);
f32 func_0067AFC8(f32);
V func_000DB420(void*, V*);
s32 func_0018F550(Self*, s32);
f32 fabsf(f32);
}
inline f32 getp(void* q, s32 n) {
    s32 id;
    f32 f;
    f32 k;
    if (func_00167510(q, &id, &f, n)) k = f * func_00167660(id);
    else k = D_00872E4C;
    return k;
}
extern "C" bool func_00186460(Self* self, Msg* m, V* a, V* b) {
    bool r = false;
    if (func_001788D0(self->f37C, 0x36)) return false;
    if (func_001788D0(self->f37C, 0x30)) return false;
    if (self->b284) {
    if (!func_00178630(self->f120, 2)) {
            f32 d = func_001F9300(b, a);
            CC_001F93C0 c1(cr(func_0016E680(self)));
            CC_001F93C0 c2(*b);
            f32 x = fabsf(func_001F9300(&c2, &c1));
            if (x > func_0067AFC8(D_008700EC * getp(self->f114, 0x17))) {
                f32 k2 = getp(self->f114, 0x18);
                if (func_001F93A0(a) > k2) {
                    func_00178640(self->f120, 6);
                    r = true;
                }
            }
            if (r) {
                func_000DB420(self->f2E0, a);
                func_000DB420(self->f2F0, b);
                self->f300 = d;
                self->f308 = func_0018F550(self, m->f20);
            }
    }
    }
    return r;
}
