#include "common.h"
class CO_000F98C0_000D2760 { public: char b[0xC]; CO_000F98C0_000D2760(const CO_000F98C0_000D2760&); ~CO_000F98C0_000D2760(); };
typedef CO_000F98C0_000D2760 Str;
struct Node;
struct It { Node* p; It(const It& o) : p(o.p) {} };
struct Pair { s32 k; Str s; };
struct Pair2 { s32 k; Str s; Pair2(const Pair& o) : k(o.k), s(o.s) {} };
struct Res { It it; s32 ok; };
struct Map { char pad[4]; char hdr[8]; };
extern "C" It func_002E1920(Map*, const s32&);
extern "C" Str func_002E1890(Map*, void*);
extern "C" Pair func_002E1800(s32, Str);
extern "C" Res func_002E1980(Map*, const Pair2&);
extern "C" void func_002E1730(Map* m, s32 k, void* a) {
    if (func_002E1920(m, k).p == (Node*)m->hdr) {
        Str s = func_002E1890(m, a);
        func_002E1980(m, Pair2(func_002E1800(k, s)));
    }
}
