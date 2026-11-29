#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct Ent { f32 a, b, c, d, e, f, g, h, i, j, k, l; };
extern "C" Ent D_0076441C[];
extern "C" char D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" int func_004251A0(char* self, int b, int idx) {
    C_0084A2C0 v;
    func_001F94C0(&v);
    v.x = 0; v.z = 0;
    v.y = D_0076441C[idx].a;
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
