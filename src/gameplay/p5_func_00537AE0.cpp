#include "common.h"
struct Ent { char p0[0xC]; s32 c; char p10[0x10]; s32 d; char p24[0x1C]; };
struct Node { char p0[4]; u16 idx; char p6[0x12]; Node* next18; Node* next1C; Ent e[1]; };
extern "C" void func_00537AE0(Node* n) {
    s32 off = n->idx << 6;
    Ent* src = (Ent*)((char*)n + off + 0x20);
    Node* p;
    p = n->next1C;
    if (p) {
        while (p) {
            Ent* e = (Ent*)((char*)p + off);
            *(s32*)((char*)e + 0x2C) = src->c;
            *(s32*)((char*)e + 0x40) = src->d;
            p = p->next1C;
        }
    }
    p = n->next18;
    if (p) {
        while (p) {
            Ent* e = (Ent*)((char*)p + off);
            *(s32*)((char*)e + 0x2C) = src->c;
            *(s32*)((char*)e + 0x40) = src->d;
            p = p->next18;
        }
    }
}
