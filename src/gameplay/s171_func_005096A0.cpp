#include "common.h"
struct N5096A0 { s32 x; N5096A0* next; char pad[8]; s32 key; char pad2[8]; s32 val; };
struct H5096A0 { s32 x; N5096A0* next; };
struct S5096A0 { char pad[0x14]; s32 count; H5096A0 head; };
struct It5096A0 {
    N5096A0* n;
    It5096A0(N5096A0* p) : n(p) {}
    bool operator!=(const It5096A0& o) const { return n != o.n; }
    void operator++() { n = n->next; }
};
extern "C" s32 func_005096A0(S5096A0* s, const s32* key) {
    if (s->count != 0) {
        It5096A0 it(s->head.next);
        It5096A0 end((N5096A0*)&s->head);
        for (; it != end; ++it) {
            if (*key == it.n->key) return it.n->val;
        }
    }
    return 0;
}
