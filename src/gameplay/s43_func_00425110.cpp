#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
struct Ent { f32 a, b, c, d, e, f, g, h, i, j, k, l; };
extern "C" Ent D_0076440C[];
extern "C" char D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" int func_00425110(char* self, int b, int idx) {
    CVector v;
    func_001F94C0(&v);
    v.x = 0; v.z = 0;
    v.y = D_0076440C[idx].a;
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
