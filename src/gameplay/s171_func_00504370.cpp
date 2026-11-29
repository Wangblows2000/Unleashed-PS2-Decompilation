#include "common.h"
struct N504370 { s32 x; N504370* next; s32 key; };
extern "C" N504370 D_0089B424;
struct It504370 {
    N504370* n;
    It504370(N504370* p) : n(p) {}
    bool operator!=(const It504370& o) const { return n != o.n; }
    void operator++() { n = n->next; }
};
extern "C" It504370 func_00504370(s32 key) {
    It504370 it(D_0089B424.next);
    It504370 end(&D_0089B424);
    for (; it != end; ++it) {
        if (it.n->key == key) return it;
    }
    return it;
}
