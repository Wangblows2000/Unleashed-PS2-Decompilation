#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct P { char pad[0x114]; void* f114; };
struct S { char pad[0x19]; u8 f19; };
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_00873414;
extern void* D_00871BA0;
extern void* D_00871BA8;
extern void* D_00871BAC;
extern "C" u8 D_0087F7B0[];
extern "C" P* func_00168CE0(S*);
extern "C" C_0084A2C0 func_0016E680(P*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_001832D0(P*, const C_0084A2C0&);
extern "C" void func_001E3FE0(P*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E760(P*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_0010D340(void*);
extern "C" s32 func_00191D50(P*, s32);
extern "C" void func_001D9340(P*, s32);
struct B16 { u32 w[3]; };
static inline f32 prm(P* t, s32 id) {
    s32 i;
    f32 f;
    if (func_00167510(t->f114, &i, &f, id)) return f * func_00167660(i);
    return D_00873414;
}
extern "C" void func_00393A90(S* self, s32 mode) {
    P* p = func_00168CE0(self);
    switch (mode) {
    case 0: {
        func_001832D0(p, func_0016F6D0(func_001F93C0(func_0016E680(p)), prm(p, 0xB4) / 2.0f));
        func_001E3FE0(p);
        B16 t0;
        func_000DCC90(&t0, D_00871BA0);
        func_0016E760(p, &t0);
        func_000D2760(&t0, -1);
        self->f19 = 1;
        break;
    }
    case 1: {
        B16 t1;
        func_000DCC90(&t1, D_00871BA8);
        func_0016E760(p, &t1);
        func_000D2760(&t1, -1);
        self->f19 = 0;
        break;
    }
    case 2: {
        B16 t2;
        func_000DCC90(&t2, D_00871BAC);
        func_0016E760(p, &t2);
        func_000D2760(&t2, -1);
        self->f19 = 0;
        break;
    }
    }
    if (func_0010D340(D_0087F7B0)) {
        if (func_00191D50(p, 2)) func_001D9340(p, 3);
    }
}
