#include "common.h"
struct Node { char pad[0x7C]; u32 m7C; Node* m80; char pad84[0x140 - 0x84]; s32 m140; };
struct Ctx { s32 m0; Node* nodes; s32 m8; };
struct Pair { s32 a, b; };
struct E8 { s32 a, b; };
struct Src { s32 m0; s32* p4; s32 m8; Pair* pC; };
struct Src3 { s32 m0; E8* p4; };
struct Src4 { s32* p0; };
extern "C" void func_0028E290(Node*, s32, s32, s32);
extern "C" void func_0028D560(Node*);
extern "C" void func_0028D5D0();
extern "C" void func_00289F10(Node*, s32, E8*, s32, f32, Node*, s32, s32, f32);
extern "C" void func_00289BA0(Ctx* ctx, s32 i, Src* s, Src3* s3, Src4* s4, s32 a5, f32 f0, Node* parent, s32 a7, f32 f1, s32 flags, s32 depth) {
    Node* node = &ctx->nodes[i];
    if (depth > 0) node->m80 = parent; else node->m80 = 0;
    if (flags & 8) {
        func_0028E290(&ctx->nodes[i], s->p4[i], a7, a5);
        ctx->nodes[i].m7C = 0;
    }
    if (flags & 2) ctx->nodes[i].m7C = 0;
    s32 skip = 0;
    if (parent && (parent->m7C & 0x8000)) {
        node->m7C &= 0xFFF87FFF;
        node->m7C |= parent->m7C & 0x78000;
    } else if (node->m7C & 0x100000) {
        skip = 1;
    } else {
        node->m7C &= 0xFFF87FFF;
    }
    if (!skip) {
        func_0028D560(&ctx->nodes[i]);
        if (s3) {
            func_00289F10(&ctx->nodes[i], s->p4[i], &s3->p4[i], s4 ? s4->p0[i] : 0, f0, parent, a7, flags, f1);
        } else {
            func_00289F10(&ctx->nodes[i], s->p4[i], 0, 0, f0, parent, a7, flags, f1);
        }
        u32 w = node->m7C;
        if (w & 0x80000) {
            node->m7C = w | 0x100000;
        } else {
            node->m7C = w & 0xFFEFFFFF;
            if (parent) node->m7C &= 0xFFEFFFFF;
        }
        s32 c = s->pC[i].a;
        if (c >= 0) func_00289BA0(ctx, c, s, s3, s4, a5, f0, node, a7, f1, flags, depth + 1);
        if (!(node->m7C & 0x100000)) {
            if (parent) parent->m7C &= 0xFFEFFFFF;
            ctx->m8 = 0;
        }
        func_0028D5D0();
    }
    s32 c2 = s->pC[i].b;
    if (c2 >= 0) func_00289BA0(ctx, c2, s, s3, s4, a5, f0, parent, a7, f1, flags, depth);
    node->m140 = 1;
}
