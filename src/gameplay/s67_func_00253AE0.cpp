#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
struct M { u32 flags; f32 a, b, c; };
extern "C" void func_001F9760(void*, void*);
extern "C" u8 D_0084A2C0[];
extern "C" int func_00253AE0(char* out, M* m, void* base, f32* v) {
    CVector t;
    func_001F9760(&t, base);
    if (m->flags & 1) t.x = m->a + v[0];
    if (m->flags & 2) t.y = m->b + v[1];
    if (m->flags & 4) t.z = m->c + v[2];
    *(void**)(out + 0xC) = D_0084A2C0;
    func_001F9760(out, &t);
    return 0;
}
