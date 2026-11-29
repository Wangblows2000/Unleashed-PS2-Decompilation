#include "common.h"
struct Ob48 { char pad[0x2EC]; u32 f2EC; };
struct T48 { char pad[44]; };
struct A48 { int f0; T48* f4; };
struct S48 {
    int f0, f4, f8;
    Ob48** pC;
    u32 n;
    A48* arr[7];
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    f32 f44;
};
extern "C" void func_0048DBC0(S48*, A48*, T48*);
extern "C" void func_0048DD20(S48*, A48*, T48*);
extern "C" void func_0048DDD0(S48*, A48*, T48*);
extern "C" void func_0048E110(S48*, A48*, T48*);
extern "C" void func_0048E450(S48*, A48*, T48*);
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_0048D170(S48* s, f32 dt) {
    switch (s->f34) {
    case 0: {
        u32 n = s->n;
        u32 i;
        for (i = 0; i < n; i++) {
            if ((~s->pC[i]->f2EC != 0) != 0) break;
        }
        if (i == n) {
            s->f34 = 1;
            s->f38 = 0;
            s->f44 = 0.0f;
        }
        break;
    }
    case 1: {
        A48* a = s->arr[s->f30];
        T48* t = &a->f4[s->f3C];
        switch (s->f30) {
        case 0: func_0048DBC0(s, a, t); break;
        case 1: func_0048DD20(s, a, t); break;
        case 2: func_0048DDD0(s, a, t); break;
        case 3: func_0048E110(s, a, t); break;
        case 4: func_0048E450(s, a, t); break;
        }
        s->f44 += func_001EC4E0(dt);
        break;
    }
    }
}
