#include "common.h"
class C_0086F090 { public: f32 x, y, z; virtual ~C_0086F090() {} };
extern "C" C_0086F090 func_009853F0(C_0086F090*, const C_0086F090&);
extern "C" int func_00680488();
struct E {
    C_0086F090 v[16];
    char pad[0x160 - 0x100];
    C_0086F090 c;
    f32 x, y, z;
    char pad2[4];
    f32 f[16];
    int a;
    f32 b;
    int state;
    int n;
};
extern char* D_00874480;
inline f32 Rnd() { return (f32)func_00680488() * 4.656613e-10f * 4.0f - 2.0f; }
extern "C" void func_0099BD40(int st, const C_0086F090& p) {
    E* e = (E*)(D_00874480 + 0x20);
    for (int i = 0; i < 32; i++, e++) {
        if (e->state == 0) {
            e->state = st;
            e->n = 2;
            e->a = 0;
            e->b = 5.5f;
            func_009853F0(&e->c, p);
            f32 z = Rnd();
            f32 x = Rnd();
            e->x = x;
            e->y = 5.5f;
            e->z = z;
            u32 j = 0;
            goto test;
        body:
            e->f[j] = 1.0f - 0.01f * (f32)(j << 4);
            func_009853F0(&e->v[j], e->c);
            j++;
        test:
            if (j < 16) goto body;
            return;
        }
    }
}
