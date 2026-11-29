#include "common.h"
struct N15A940 { s32 type; s32 a; s32 b; s32 next; };
struct P15A940 {
    char* end; s32 unk4; char* cur; char pad0C[0x8];
    N15A940* nodes; s32 cap; s32 count; char pad20[0xC];
    void* jmp; const char** err;
};
extern "C" void* func_0011C860(void* p, s32 oldSize, s32 newSize);
extern "C" void func_00680D18(void* jb, s32 v);
extern "C" s8 func_0015A1E0(P15A940* p);
extern "C" s32 func_0015A2F0(P15A940* p, s32 f);
extern "C" char D_007ACCF0[];
extern "C" char D_007ACD00[];
extern "C" char D_007ACD18[];
extern "C" char D_007ACD30[];
static inline void fail(P15A940* p, const char* msg) {
    if (p->err) *p->err = msg;
    func_00680D18(p->jmp, -1);
}
static inline s32 push(P15A940* p, s32 type) {
    if (p->cap < p->count + 1) {
        s32 c = p->cap;
        p->cap = c * 2;
        p->nodes = (N15A940*)func_0011C860(p->nodes, c * 16, c * 2 * 16);
    }
    N15A940* n = &p->nodes[p->count++];
    n->type = type;
    n->a = -1;
    n->b = -1;
    n->next = -1;
    return p->count - 1;
}
extern "C" s32 func_0015A940(P15A940* p) {
    s32 head;
    s32 prev = -1;
    if (*p->cur == '^') {
        head = push(p, 0x107);
        p->cur++;
    } else {
        head = push(p, 0x105);
    }
    if (*p->cur == ']') fail(p, D_007ACCF0);
    s32 last = head;
    while (*p->cur != ']' && p->cur != p->end) {
        if (*p->cur == '-' && prev != -1) {
            if (*p->cur++ == ']') fail(p, D_007ACD00);
            s32 r = push(p, 0x108);
            if (*p->cur < prev) fail(p, D_007ACD18);
            if (p->nodes[prev].type == 0x106) fail(p, D_007ACD30);
            p->nodes[r].a = p->nodes[prev].type;
            p->nodes[r].b = func_0015A1E0(p);
            p->nodes[last].next = r;
            prev = -1;
            last = r;
        } else {
            if (prev != -1) {
                p->nodes[last].next = prev;
                last = prev;
                prev = func_0015A2F0(p, 1);
            } else {
                prev = func_0015A2F0(p, 1);
            }
        }
    }
    if (prev != -1) p->nodes[last].next = prev;
    p->nodes[head].a = p->nodes[head].next;
    p->nodes[head].next = -1;
    return head;
}
