#include "common.h"
struct RNode { s32 op; s32 a; s32 b; s32 c; };
struct RX {
    s32 f0;
    s32 f4;
    char* src;
    s32 fC;
    s32 f10;
    RNode* nodes;
    s32 cap;
    s32 count;
};
extern "C" void* func_0011C860(void* p, s32 o, s32 n);
extern "C" s32 func_0015ACF0(RX* r);
static inline s32 emit(RX* r, s32 op, s32 a, s32 b, s32 c) {
    if (r->cap < r->count + 1) {
        s32 cap = r->cap;
        r->cap = cap * 2;
        r->nodes = (RNode*)func_0011C860(r->nodes, cap * 16, cap * 32);
    }
    s32 i = r->count++;
    RNode* n = &r->nodes[i];
    n->op = op;
    n->a = a;
    n->b = b;
    n->c = c;
    return r->count - 1;
}
extern "C" s32 func_0015B400(RX* r) {
    s32 a = -1;
    if (*r->src == '^') {
        r->src++;
        a = emit(r, 0x10B, -1, -1, -1);
    }
    s32 b = func_0015ACF0(r);
    if (a != -1) {
        r->nodes[a].c = b;
    } else {
        a = b;
    }
    if (*r->src == '|') {
        r->src++;
        s32 n = emit(r, 0x101, -1, -1, -1);
        r->nodes[n].a = a;
        r->nodes[n].b = func_0015B400(r);
        a = n;
    }
    return a;
}
