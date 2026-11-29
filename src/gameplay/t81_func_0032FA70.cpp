#include "common.h"
struct P { u8 p0[0x114]; void* u114; };
struct O { u8 p0[0x70]; u8 b70; u8 p71[3]; f32 f74; f32 f78; };
extern "C" {
extern f32 D_00873354;
P* func_00164070();
void func_001856D0(P* p, s32 n);
void func_0016E2C0(P* p, s32 n);
s32 func_001E2B90(P* p);
s32 func_001D8950(P* p);
void func_001D82E0(P* p, s32 a, s32 b);
s32 func_001E3750(P* p);
void func_0032FDE0(O* o);
void func_00176D50(O* o);
void func_00185AB0(P* p, f32 f);
void func_001E3960(P* p);
s32 func_00167510(void* a, s32* h, f32* f, s32 n);
f32 func_00167660(s32 h);
}
extern "C" void func_0032FA70(O* o) {
    P* p = func_00164070();
    func_001856D0(p, 0x2A);
    func_0016E2C0(p, 1);
    if (func_001E2B90(p)) {
        func_001D82E0(p, func_001E2B90(p), func_001D8950(p));
        if (!(u8)func_001E3750(p)) {
            func_0032FDE0(o);
            return;
        }
    }
    func_00176D50(o);
    func_00185AB0(p, -1.0f);
    func_001E3960(p);
    o->f74 = 0.2f;
    o->b70 = 1;
    s32 h;
    f32 f;
    o->f78 = func_00167510(p->u114, &h, &f, 0x130) ? f * func_00167660(h) : D_00873354;
}
