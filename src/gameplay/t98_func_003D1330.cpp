#include "common.h"
struct S { char pad[0x1A0]; void* x1A0; char pad1A4[0x44]; char m1E8[0x28]; s32 x210; s32 x214; s32 x218; };
extern "C" s32 func_003D1A10(S*);
extern "C" void func_003D1CF0(S*, s32);
extern "C" void func_003D1B70(S*);
extern "C" f32 func_003D8380(void*);
extern "C" s32 func_001F8160(void*);
extern "C" s32 func_003D8530(void*);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003D14C0(S*);
inline bool inRange(f32 v) { return 240.0f <= v && v < 340.0f; }
extern "C" void func_003D1330(S* s) {
    s32 st = func_003D1A10(s);
    if (s->x214 != st) {
        switch (st) {
        case 1:
            func_003D1CF0(s, 0);
            break;
        case 3:
            func_003D1CF0(s, 0);
            func_003D1CF0(s, 2);
            if (!s->x218) func_003D1B70(s);
            break;
        case 0:
        case 2:
            func_003D1CF0(s, 0);
            func_003D1CF0(s, 1);
            s->x218 = 0;
            break;
        }
        s->x214 = st;
    }
    s32 ok = 1;
    if (s->x210) {
        f32 v = func_003D8380(s->m1E8);
        s32 b = inRange(v);
        if (b) ok = 0;
    }
    if (ok) {
        if (func_001F8160(s->x1A0) && !func_003D8530(s->m1E8)) {
            func_003D83D0(s->m1E8, 0.0f);
            func_003D84C0(s->m1E8, 1.0f);
        }
        func_003D14C0(s);
    }
}
