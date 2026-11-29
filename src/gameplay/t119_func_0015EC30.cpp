#include "common.h"
struct Node { s32 id; s32 m4; f32 m8; s32 mC; f32 m10; char p14[0x34 - 0x14]; s32 m34; s32 m38; s32 m3C; };
struct S { char p0[0x1E8]; Node** m1E8; u32 m1EC; char p1F0[0x228 - 0x1F0]; char m228[0x254 - 0x228]; s32 m254; Node* m258; };
extern "C" {
s32 func_00161A70(S* s, s32 id);
void func_0015EEA0(S* s, s32 a, s32 b);
f32 func_001602B0(void* p);
s32 func_0015F420(S* s);
void func_0015F1F0(S* s);
}
static inline Node* Get(S* s, s32 id) {
    if (s->m1E8) {
        if (id != -1) {
            if (id >= 0 && (u32)id < s->m1EC) return s->m1E8[id];
        }
    }
    return 0;
}
static inline Node* Resolve(S* s, Node* n) {
    if (n && n->id != -1 && func_00161A70(s, n->id)) return Get(s, n->id);
    return n;
}
static inline bool Jump(S* s, Node* n) {
    if (n) {
        Node* p = Resolve(s, n);
        if (p != n) {
            func_0015EEA0(s, p->m34, 0);
            return true;
        }
    }
    return false;
}
static inline bool Changed(S* s) {
    Node* r = s->m258;
    if (r) {
        s32 v = func_0015F420(s);
        if (s->m254 != v) {
            if (v == 1 && r->m38 != -1) return true;
            if (v == 2 && r->m3C != -1) return true;
            if (s->m254) return true;
        }
    }
    return false;
}
extern "C" void func_0015EC30(S* s, Node* node) {
    if (!Jump(s, node) && node) {
        Node* q = node;
        if (q) {
            f32 t = func_001602B0(s->m228);
            while (q) {
                if (q->m4 != -1 && q->m8 < t) {
                    q = Get(s, q->m4);
                } else if (q->mC != -1 && !(q->m10 <= t)) {
                    q = Get(s, q->mC);
                } else {
                    break;
                }
            }
        }
        if (q != node) func_0015EEA0(s, q->m34, 0);
    }
    if (Changed(s)) func_0015F1F0(s);
}
