#include "common.h"
struct E { u8 b[0x2C]; };
struct It { E* p; It(E* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct V { u32 unk0; u32 n; E* base; };
extern "C" It func_0098AC00(V* v) {
    return It(v->base + v->n);
}
