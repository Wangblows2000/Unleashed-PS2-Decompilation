// near miss: 70/75, '*' case: a2+1 vs hidden-return a0 scheduled around jal
#include "common.h"
struct It {
    char* p;
    It(char* q) : p(q) {}
    char& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator+(int n) const { return It(p + n); }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
};
struct Str;
extern "C" It func_000FE5C0(Str*, It, char);
struct Str {
    union { u32 w0; struct { u8 l : 1; u8 sz : 7; } sht; };
    u32 w4;
    char* p8;
    u32 is_long() const { return w0 & 1; }
    char* data() { return is_long() ? p8 : (char*)this + 1; }
    u32 size() const { return is_long() ? w4 : sht.sz; }
    It begin() { return It(data()); }
    It end() {
        char* d; u32 n;
        if (!is_long()) { d = (char*)this + 1; n = sht.sz; } else { d = p8; n = w4; }
        return It(d + n);
    }
    It insert(It pos, char c) { return func_000FE5C0(this, pos, c); }
};
extern "C" void func_002E6640(Str* s) {
    for (It it = s->begin(); it != s->end(); ++it) {
        char c = *it;
        if (c == '.') {
            it = s->insert(it, '\\');
            ++it;
        } else if (c == '?') {
            *it = '.';
        } else if (c == '*') {
            *it = '.';
            ++it;
            it = s->insert(it, '*');
        } else if (c == '$' || c == '^') {
            it = s->insert(it, '\\');
            ++it;
        }
    }
}
