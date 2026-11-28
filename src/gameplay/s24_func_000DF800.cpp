#include "common.h"
extern "C" void func_0051F240();
extern "C" void func_0051F3C0(f32 a, f32 b, f32 c);
extern "C" void func_00517F30(void* o, void* s);
extern "C" void func_0051F640(void* o, void* a, void* b, f32 f);
extern "C" void func_0051F680(int a, void* m, int b);
extern "C" void func_0051F3F0(int a, int b);
extern "C" void func_00520C30(void* m);
extern "C" void func_005202E0(void* m);
extern "C" void func_005202F0();
extern "C" void func_000DF800(char* self, void* s, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    struct Loc { char m[0x40]; f32 v[4]; char w[0x30]; char x[0x10]; } L;
    func_0051F240();
    func_0051F3C0(a, b, c);
    L.v[0] = e;
    L.v[1] = f;
    L.v[2] = g;
    L.v[3] = d;
    func_00517F30(L.x, s);
    func_0051F640(L.w, L.v, L.x, 1.0f);
    func_0051F680(0, L.w, 1);
    func_0051F3F0(0, 1);
    func_00520C30(L.m);
    func_005202E0(L.m);
    func_005202F0();
    self[0xA04] = 0;
}
