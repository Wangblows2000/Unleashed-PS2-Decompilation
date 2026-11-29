#include "common.h"
class UnkVirtA_00101E20 {
public:
    char pad[0x18];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual s32 v4(); virtual s32 v5(); virtual void v6(s32 a, s32 b);
};
class UnkVirtB_00101E20 {
public:
    char pad[0x24];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(s32 a, u32 b, bool c, bool d); virtual void v7();
};
struct TabA { s32 f0; u32 n; UnkVirtA_00101E20** p; };
struct TabB { s32 f0; u32 n; UnkVirtB_00101E20** p; };
struct Node {
    char pad0[4]; s32 f4; s32 f8;
    char padC[0x130 - 0xC];
    s32 f130; u32 f134; u32 f138;
    Node* f13C; Node* f140;
};
struct O { char pad0[0x14]; Node* f14; char pad18[4]; u32 f1C; char pad20[4]; u16 f24; u16 f26; };
extern "C" {
extern TabA* D_00872D84;
extern TabB* D_00872D80;
void func_000FFF90(u32, bool, bool);
void func_000FFF70(u32);
void func_00101C70(O*, Node*, UnkVirtB_00101E20*, UnkVirtA_00101E20*);
void func_00101AB0(O*, Node*, UnkVirtB_00101E20*, UnkVirtA_00101E20*);
void func_00101890(O*, Node*, UnkVirtB_00101E20*, UnkVirtA_00101E20*);
void func_00101610(O*, Node*, UnkVirtB_00101E20*, UnkVirtA_00101E20*);
void func_00101E20(O* self) {
    UnkVirtA_00101E20* a = 0;
    UnkVirtB_00101E20* b = 0;
    Node* n;
    s32 sa;
    s32 sb;
    func_000FFF90(self->f1C & 1, (self->f1C & 2) != 0, (self->f1C & 4) != 0);
    n = self->f14;
    while (n) {
        Node* pr = n->f140;
        if (!pr || n->f130 != pr->f130) {
            TabA* ta = D_00872D84;
            if (ta) a = (n->f138 < ta->n) ? ta->p[n->f138] : 0;
            TabB* tb = D_00872D80;
            if (tb) b = (n->f134 < tb->n) ? tb->p[n->f134] : 0;
            if (a) {
                if (self->f1C & 0x40) {
                    sa = a->v4();
                    sb = a->v5();
                    a->v6(self->f24, self->f26);
                }
                a->v3();
            }
            if (b) {
                u32 fl = self->f1C;
                b->v6(n->f8, fl & 1, (fl & 2) != 0, (fl & 4) != 0);
            }
        }
        switch (n->f4) {
        case 0: break;
        case 1: func_00101C70(self, n, b, a); break;
        case 2: func_00101AB0(self, n, b, a); break;
        case 3: func_00101890(self, n, b, a); break;
        case 4: func_00101610(self, n, b, a); break;
        }
        if (!n->f13C || n->f130 != n->f13C->f130) {
            if (b) b->v7();
            if (a && (self->f1C & 0x40)) a->v6(sa, sb);
        }
        n = n->f13C;
    }
    func_000FFF70(self->f1C & 1);
}
}
