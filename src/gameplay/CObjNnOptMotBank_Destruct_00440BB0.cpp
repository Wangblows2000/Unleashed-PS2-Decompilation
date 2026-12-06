#include "common.h"
// Deleting destructor (TENTATIVE): vptr D_00859420 at +0x1C, clears D_008736C4, destroys a 16-element
// array of 0x28-byte members at +0x48 (func_005396D0 with dtor func_004408D0), unlinks and frees the
// type-1 nodes of the list at +0x20, frees +0x34, then calls base destructor TObject_Destruct.
extern "C" u8 D_00859420[];
extern "C" s32 D_008736C4;
extern "C" void func_005396D0(void* a, void* d, s32 sz, s32 n);
extern "C" void func_004408D0(void);
extern "C" void func_000D6BF0(void* p);
extern "C" void TObject_Destruct(void* p, s32 f);
struct T85N_00440BB0 {
    s32 type;
    char pad4[0x10];
    void* p14;
    char pad18[8];
    T85N_00440BB0* prev;
    T85N_00440BB0* next;
};
struct T85L_00440BB0 {
    char pad0[0x14];
    void* p14;
    char pad18[0xC];
    T85N_00440BB0* head;
};
extern "C" char* CObjNnOptMotBank_Destruct(char* self, s16 f) {
    if (self) {
        *(u8**)(self + 0x1C) = D_00859420;
        D_008736C4 = 0;
        func_005396D0(self + 0x48, (void*)func_004408D0, 0x28, 0x10);
        if ((T85L_00440BB0*)(self + 0x20)) {
            T85N_00440BB0* n = ((T85L_00440BB0*)(self + 0x20))->head;
            while (n) {
                if (n->type == 1) {
                    T85N_00440BB0* b = n->next;
                    T85N_00440BB0* a = n->prev;
                    T85N_00440BB0* c = a->next;
                    a->next = b;
                    b->next = c;
                    if (c) c->prev = b;
                    b->prev = a;
                    if (n) {
                        if (n->p14) {
                            func_000D6BF0(n->p14);
                            n->p14 = 0;
                        }
                        func_000D6BF0(n);
                    }
                    n = n->next;
                } else {
                    n = n->next;
                }
            }
            if ((T85L_00440BB0*)(self + 0x20)) {
                if (*(void**)(self + 0x34)) {
                    func_000D6BF0(*(void**)(self + 0x34));
                    *(void**)(self + 0x34) = 0;
                }
            }
        }
        TObject_Destruct(self, 0);
        if (f > 0) func_000D6BF0(self);
    }
    return self;
}
/* CObjNnOptMotBank_Destruct was func_00440BB0 (address 0x00440BB0); evidence: analysis/naming/names.csv */
