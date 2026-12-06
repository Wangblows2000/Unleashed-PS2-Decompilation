#include "common.h"
extern "C" void func_005483E0(void*, int, int);

struct Buf_0053C430 {
    char* data;
    int size;
    unsigned cap : 30;
};

struct Obj_0053C430 {
    char pad[8];
    Buf_0053C430* buf;
    int n;
};

extern "C" void func_0053C430(Obj_0053C430* o) {
    o->buf->size = 0;
    o->n = 0;
    Buf_0053C430* b = o->buf;
    int need = b->size + 1;
    if ((int)b->cap < need) {
        int c = b->cap * 2;
        func_005483E0(b, (need < c) ? c : need, 1);
    }
    o->buf->data[(unsigned)o->buf->size] = 0;
}
