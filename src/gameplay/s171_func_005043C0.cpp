#include "common.h"
struct N5043C0 { s32 x; N5043C0* next; s32 k8; s32 key; };
extern "C" N5043C0 D_0089B424;
struct It5043C0 {
    N5043C0* n;
    It5043C0(N5043C0* p) : n(p) {}
    bool operator!=(const It5043C0& o) const { return n != o.n; }
    void operator++() { n = n->next; }
};
extern "C" It5043C0 func_005043C0(s32 key) {
    It5043C0 it(D_0089B424.next);
    It5043C0 end(&D_0089B424);
    for (; it != end; ++it) {
        if (it.n->key == key) return it;
    }
    return it;
}
