#include "common.h"
extern "C" s16 func_003248E0(int a);
extern "C" u8 D_0084A520[];
extern "C" int D_008709CC;
extern "C" int D_00872CDC;
struct N {
    int w0; s16 h4; s16 h6; N* n8; N* nC; N* p10; N* c14; s16 h18; s16 h1A; void* vt;
};
extern "C" N* TObject_Construct(N* self, N* parent) {
    self->vt = D_0084A520;
    self->h4 = 0;
    self->h1A = func_003248E0(1);
    self->h18 = 0;
    self->p10 = parent;
    self->c14 = 0;
    self->w0 = D_008709CC;
    if (!parent) {
        self->n8 = self;
        self->nC = 0;
    } else {
        N* c = parent->c14;
        if (c) {
            self->n8 = c->n8;
            self->nC = 0;
            c->n8->nC = self;
            c->n8 = self;
        } else {
            self->n8 = self;
            parent->c14 = self;
            self->nC = 0;
        }
    }
    D_00872CDC++;
    return self;
}
/* TObject_Construct was func_000E4520 (address 0x000E4520); evidence: analysis/naming/names.csv */
