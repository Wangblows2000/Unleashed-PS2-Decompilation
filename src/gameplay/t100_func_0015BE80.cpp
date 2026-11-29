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
    s32 ngroups;
    void* groups;
    s32 f28;
    void* jmp;
    char** err;
};
extern "C" char D_007ACDE0[];
extern "C" void* func_0011C850(s32 n);
extern "C" void* func_0011C860(void* p, s32 o, s32 n);
extern "C" s32 func_00681AF0(char* s);
extern "C" s32 func_00680CC0(void* j);
extern "C" void func_00680D18(void* j, s32 v);
extern "C" s32 func_0015B400(RX* r);
extern "C" void func_0015C020(RX* r);
extern "C" void func_0067ECC8(void* p, s32 c, s32 n);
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
extern "C" RX* func_0015BE80(char* s, char** err) {
    RX* r = (RX*)func_0011C850(0x34);
    r->f4 = 0;
    r->f0 = 0;
    r->src = s;
    r->cap = func_00681AF0(s);
    r->nodes = (RNode*)func_0011C850(r->cap << 4);
    r->count = 0;
    r->groups = 0;
    r->ngroups = 0;
    s32 g = r->ngroups++;
    r->fC = emit(r, 0x102, -1, g, -1);
    r->err = err;
    r->jmp = func_0011C850(0xD0);
    if (func_00680CC0(r->jmp) == 0) {
        r->nodes[r->fC].a = func_0015B400(r);
        if (*r->src != 0) {
            if (r->err) *r->err = D_007ACDE0;
            func_00680D18(r->jmp, -1);
        }
        r->groups = func_0011C850(r->ngroups << 3);
        func_0067ECC8(r->groups, 0, r->ngroups << 3);
        return r;
    } else {
        func_0015C020(r);
        return 0;
    }
}
