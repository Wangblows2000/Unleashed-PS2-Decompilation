#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
extern "C" char* D_00872F48;
extern "C" C_0084A2C0 func_001F9D00(const void* p);
extern "C" C_0084A2C0* func_001EF220(void* s);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93B0(const C_0084A2C0* v);
struct S24F480 {
    char pad0[0x37C];
    u8 b37C;
    char pad37D[0x440 - 0x37D];
    f32 f440, f444, f448;
    char pad44C[0xA54 - 0x44C];
    s32 nA54;
    char padA58[0x2BC0 - 0xA58];
    C_0084A2C0 v2BC0;
};
extern "C" s32 func_0024F480(S24F480* s) {
    if (s->b37C == 1) {
        s32 st = s->nA54;
        if (st == 0 || st == 0xB) {
            if (s->f440 * s->f440 + s->f448 * s->f448 < 0.0024999997f) return 1;
        }
    }
    bool c = func_001EF220(s)->y < func_001F9D00(D_00872F48 + 0x40).y - 2.0f;
    if (c) return 1;
    C_0084A2C0 d = func_000ED2F0(s->v2BC0, *func_001EF220(s));
    if (func_001F93B0(&d) < 0.0001f) return 1;
    return 0;
}
