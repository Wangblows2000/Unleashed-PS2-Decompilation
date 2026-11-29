#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 C;
extern "C" {
C func_0016DE60(void* s);
C func_001835D0(void* s);
C func_0016F6D0(const C& a, f32 k);
C func_000ED300(const C& a, const C& b);
C func_000ED2F0(const C& a, const C& b);
f32 func_001F93A0(const C* a);
void func_00188120(void* s, f32 v);
s32 func_00201E90(void* o, C* a, C* b, C* c, C* d, s32 e);
s32 func_00167510(void* o, s32* a, f32* b, s32 n);
f32 func_00167660(s32 a);
extern s32 D_00872FAC;
extern f32 D_00872E4C;
void func_001886E0(char* self) {
    s32 x;
    f32 y;
    C p = func_000ED300(func_0016DE60(self), func_0016F6D0(func_001835D0(self), 0.1f));
    C q = func_000ED300(p, func_0016F6D0(func_001835D0(self), 1.0f));
    C r;
    C s;
    if (func_00201E90(*(void**)(self + 0x478), &r, &s, &p, &q, D_00872FAC)) {
        func_00188120(self, func_001F93A0(&func_000ED2F0(func_0016DE60(self), r)));
    } else {
        f32 v;
        if (func_00167510(*(void**)(self + 0x114), &x, &y, 0x22)) {
            v = y * func_00167660(x);
        } else {
            v = D_00872E4C;
        }
        func_00188120(self, v);
    }
}
}
