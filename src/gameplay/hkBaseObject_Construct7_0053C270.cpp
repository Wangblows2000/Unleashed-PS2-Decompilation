#include "common.h"
struct Pool { char p0[0x20]; int cap; char p1[0x34 - 0x24]; void* head; int n; };
struct Arr { void* data; s32 size; struct { unsigned cap:30; unsigned locked:1; unsigned dontDealloc:1; } c; };
struct Obj { void* vt; u16 memSize; char pad6[2]; Arr* arr; char padC[4]; s32 f10; };
extern Pool* D_00872F58[];
extern "C" char D_0085D690[];
extern "C" char D_0085DDA0[];
extern "C" char D_0085DB50[];
extern "C" char D_0084AE90[];
extern "C" void func_00552AF0(Pool*, void*, s32, s32);
extern "C" void func_00552630(Pool*, int, void*);
extern "C" Obj* hkBaseObject_Construct7(Obj* self, s16 flags) {
    if (self) {
        self->vt = D_0085D690;
        if (self->f10 == 0) {
            Arr* p = self->arr;
            if (p) {
                if (!(*(volatile u32*)&p->c & 0x80000000)) {
                    func_00552AF0(D_00872F58[0], p->data, p->c.cap, 0x16);
                }
                if (p) {
                    Pool* g = D_00872F58[0];
                    int n = g->n;
                    if (n >= g->cap) {
                        func_00552630(g, 2, p);
                    } else {
                        g->n = n + 1;
                        *(void**)p = g->head;
                        g->head = p;
                    }
                }
            }
        }
        if (self) {
            self->vt = D_0085DDA0;
            if (self) {
                self->vt = D_0085DB50;
                if (self) {
                    self->vt = D_0084AE90;
                }
            }
        }
        if (flags > 0) {
            func_00552AF0(D_00872F58[0], self, self->memSize, 0x19);
        }
    }
    return self;
}
/* hkBaseObject_Construct7 was func_0053C270 (address 0x0053C270); evidence: analysis/naming/names.csv */
