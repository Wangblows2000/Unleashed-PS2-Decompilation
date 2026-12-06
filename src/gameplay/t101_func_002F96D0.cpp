#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct Info { s32 a; s32 b; f32 c; s32 score; };
struct E { Info info; CVector pos; };
struct T {
    s32 f0; char p4[4]; f32 f8; char pC[4]; s32 f10; f32 f14; s32 f18; char p1C[0x14];
    E e[0x10];
    Info cur;
    CVector pos;
};
extern "C" s32 func_002F9880(T*);
extern "C" void func_002F9FC0(E*, s32, f32, s32, s32);
extern "C" CVector func_000DB420(void*, const void*);
extern "C" void func_002F9BF0(T*);
extern "C" s32 func_002F96D0(T* t, s32 a, s32 b, s32 c, f32 x) {
    if (t->f0 == 2) return 0;
    t->cur.a = 0;
    s32 did = 0;
    if (func_002F9880(t)) return 1;
    if (t->f14 + x <= t->f8) {
        did = 1;
        func_002F9FC0(&t->e[t->f10], a, x, b, c);
        t->f10++;
    } else if (t->f18 < b) {
        s32 n = t->f10;
        did = 1;
        s32 best = 100;
        s32 bi = 0;
        for (s32 i = 0; i < n; i++) {
            if (t->e[i].info.score < best) {
                best = t->e[i].info.score;
                bi = i;
            }
        }
        t->cur = t->e[bi].info;
        func_000DB420(&t->pos, &t->e[bi].pos);
        func_002F9FC0(&t->e[bi], a, x, b, c);
    }
    if (!did) return 0;
    func_002F9BF0(t);
    return 1;
}
