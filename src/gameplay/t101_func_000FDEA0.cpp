#include "common.h"
struct Str { u32 w[3]; };
struct Vec { s32 cap; s32 size; Str* data; };
struct Tag { Tag() {} };
struct E { char p[8]; const char* f8; char pC[0x20]; };
struct O { char p[0x1C]; s32 n; E* e; };
extern "C" void func_000DCC90(Str*, const char*);
extern "C" void func_000FDDD0(Str*);
extern "C" void func_000FDC40(Str*);
extern "C" void* func_0015BE80(const char*, s32*);
extern "C" s32 func_0015C0A0(void*, const char*);
extern "C" void func_000FE660(Vec*, Str*, s32, Str*);
extern "C" void func_000D2760(Str*, s32);
extern "C" void func_0015C020(void*);
extern "C" void func_000FE4A0(Vec*, Str*, Str*, Tag);
extern "C" void func_000D23E0(Vec*, s32);
static inline const char* cs(Str* s) { return (s->w[0] & 1) ? (const char*)s->w[2] : (const char*)s + 1; }
extern "C" s32 func_000FDEA0(Vec* ret, O* o, const char* name) {
    s32 k;
    Vec v;
    v.cap = 0;
    v.size = 0;
    v.data = 0;
    Str s;
    func_000DCC90(&s, name);
    func_000FDDD0(&s);
    func_000FDC40(&s);
    void* h = func_0015BE80(cs(&s), &k);
    for (s32 i = 0; i < o->n; i++) {
        Str t;
        func_000DCC90(&t, o->e[i].f8);
        func_000FDDD0(&t);
        if (func_0015C0A0(h, cs(&t))) {
            Str u;
            func_000DCC90(&u, o->e[i].f8);
            func_000FE660(&v, v.data + v.size, 1, &u);
            func_000D2760(&u, -1);
        }
        func_000D2760(&t, -1);
    }
    func_0015C020(h);
    ret->cap = 0;
    ret->size = 0;
    ret->data = 0;
    func_000FE4A0(ret, v.data, v.data + v.size, Tag());
    func_000D2760(&s, -1);
    func_000D23E0(&v, 0);
    return 0;
}
