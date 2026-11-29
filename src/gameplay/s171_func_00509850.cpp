#include "common.h"
struct N509850 { s32 x; N509850* next; char pad[8]; s32 key; };
struct H509850 { s32 x; N509850* next; };
struct S509850 { char pad[0x14]; s32 count; H509850 head; };
struct It509850 {
    N509850* n;
    It509850(N509850* p) : n(p) {}
    bool operator!=(const It509850& o) const { return n != o.n; }
    void operator++() { n = n->next; }
};
extern "C" s32 func_00509850(S509850* s) {
    s32 id = 1;
    if (s->count != 0) {
        It509850 it(s->head.next);
        It509850 end((N509850*)&s->head);
        while (it != end) {
            if (id == it.n->key) {
                id++;
                it = It509850(s->head.next);
            } else {
                ++it;
            }
        }
    }
    return id;
}
