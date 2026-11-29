#include "common.h"
struct It {
    f32* p;
    It(f32* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    bool operator<(const It& o) const { return p < o.p; }
    It& operator++() { ++p; return *this; }
    It operator+(int n) const { return It(p + n); }
    It operator-(int n) const { return It(p - n); }
    f32& operator*() const { return *p; }
};
static inline It min_el(It first, It last) {
    It r = first;
    if (first != last) {
        for (It j = first + 1; j != last; ++j) {
            if (*j < *r) r = j;
        }
    }
    return r;
}
static inline void iswap(It a, It b) { f32 t = *a; *a = *b; *b = t; }
extern "C" void func_0022E690(It first, It last) {
    if (first != last) {
        It end = last - 1;
        for (It i = first; i < end; ++i) {
            It m = min_el(i, last);
            if (m != i) iswap(m, i);
        }
    }
}
