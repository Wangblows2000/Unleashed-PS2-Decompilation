#include "common.h"
extern int D_00872DB4;
extern "C" {
void func_00111890(void*, void*);
void func_00111A50(void*, void*);
void func_00111D40(void*, void*);
short* func_002F6960(void*, int);
struct R { short h; short p; int a; int w; };
R* func_002F6980(void*, int);
}
struct T { char pad[0x94]; void* f94; void* f98; char pad2[8]; void* fA4; void* fA8; char pad3[0x73C - 0xAC]; char arr[0xC]; int n; };
struct Ev { char pad[0x10]; int id; int f14; };
extern "C" void func_00111780(T* t, Ev* e) {
    if (e->id == 10) D_00872DB4--;
    if (e->f14 == 0) {
        if (t->f94) func_00111890(t, t->f94);
        t->f94 = 0;
        if (t->f98) func_00111A50(t, t->f98);
        t->f98 = 0;
        t->fA4 = 0;
        if (t->fA8) func_00111D40(t, t->fA8);
        t->fA8 = 0;
        for (int i = 0; i < t->n; i++) {
            int id = e->id;
            if (*func_002F6960(t->arr, i) == id) {
                func_002F6980(t->arr, i)->h = id;
                func_002F6980(t->arr, i)->w = 0;
            }
        }
    }
}
