#include "common.h"
struct T62Tab { f32 a; f32 b; char pad[20]; };
extern "C" T62Tab D_007F2E98[];
struct T62P { char pad[0x10]; f32 f10; };
struct T62S {
    char pad0[4]; u16 h4; char pad6[0x170 - 6];
    s32 i170; T62P* p174; f32 f178; f32 f17C;
};
extern "C" void func_003CEFA0(T62S* s);
extern "C" void func_003CEF00(T62S* s, f32 dt) {
    if ((s->f17C -= dt) <= 0.0f) {
        s->h4 |= 1;
        return;
    }
    f32 a = D_007F2E98[s->i170].a;
    f32 inc = a / D_007F2E98[s->i170].b; dt *= inc;
    s->f178 += dt;
    if (!(s->f178 < a)) s->f178 = a;
    s->p174->f10 = s->f178;
    func_003CEFA0(s);
}
