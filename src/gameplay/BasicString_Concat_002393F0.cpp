#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Tag { Tag() {} };
struct Str;
extern "C" void func_000F98C0(Str* d, const Str* s);
struct Str {
    u8 f : 1;
    u8 sz : 7;
    u8 p1[3];
    u32 size;
    char* data;
    Str() { u32* w = (u32*)this; for (u32 i = 0; i < 3; i++) w[i] = 0; }
    Str(const Str& o) { func_000F98C0(this, &o); }
    ~Str() { if (*(u32*)this & 1) func_000D6BF0(data); }
    void get(const char*& p, u32& n) const {
        if (!(*(u32*)this & 1)) {
            p = (const char*)this + 1;
            n = sz;
        } else {
            p = data;
            n = size;
        }
    }
};
extern "C" void BasicString_Reserve(Str* s, u32 n);
extern "C" Str* BasicString_ReplaceRange(Str* s, u32 pos, u32 n, const char* first, const char* last, Tag t);
extern "C" Str BasicString_Concat(const Str& a, const Str& b) {
    Tag tb;
    Tag ta;
    Str t;
    u32 m;
    const char* q;
    u32 n;
    const char* p;
    a.get(p, n);
    b.get(q, m);
    BasicString_Reserve(&t, n + m);
    Str* r = BasicString_ReplaceRange(&t, 0, 0, p, p + n, ta);
    BasicString_ReplaceRange(r, n, 0, q, q + m, tb);
    return t;
}
/* BasicString_Concat was func_002393F0 (address 0x002393F0); evidence: analysis/naming/names.csv */
