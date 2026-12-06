#include "common.h"
extern "C" void func_005483E0(void*, int, int);
extern "C" void func_00549B50(void*, const void*, int);

struct Buf_0053C4B0 {
    char* data;
    int size;
    unsigned cap : 30;
    void reserve(int need) {
        if ((int)cap < need) {
            int c = cap * 2;
            func_005483E0(this, (need < c) ? c : need, 1);
        }
    }
};

struct Obj_0053C4B0 {
    char pad[8];
    Buf_0053C4B0* buf;
    int pos;
};

extern "C" int func_0053C4B0(Obj_0053C4B0* o, const void* src, int n) {
    Buf_0053C4B0* b = o->buf;
    int avail = b->size - o->pos;
    if (avail < n) {
        int sz = n + b->size - avail;
        b->reserve(sz + 1);
        o->buf->size = sz;
        *(char*)(sz + (int)o->buf->data) = 0;
    } else {
        if (b->size < (int)b->cap) b->data[b->size] = 0;
    }
    func_00549B50(o->buf->data + o->pos, src, n);
    o->pos += n;
    return n;
}
