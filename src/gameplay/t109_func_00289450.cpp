#include "common.h"
struct Key { char* s; int i; };
struct Node { int n; int* vals; Key* keys; int nc; Node* kids; Key* ckeys; };
extern "C" char D_007CB7F8[], D_007CB808[];
extern "C" char* func_00681700(char* s, int c);
extern "C" int func_00681AF0(char* s);
extern "C" char* func_0028DEF0(int n, char* file, int line);
extern "C" void func_00681F90(char* d, char* s, int n);
extern "C" Key* func_0067B5B0(Key* k, Key* base, u32 n, int sz, void* cmp);
extern "C" void func_0028DF20(char* p);
extern "C" void func_006819D8(char* d, char* s);
extern "C" int func_00288FC0(const void* a, const void* b);
extern "C" int func_00289450(char* path, Node* t, int* out) {
    Key k2;
    Key k1;
    s32 has = func_00681700(path, '/') != 0;
    if (has) {
        char* buf = func_0028DEF0(func_00681AF0(path) + 1, D_007CB7F8, 0x305);
        if (!buf) return 0;
        char* sl = func_00681700(path, '/');
        func_00681F90(buf, path, sl - path);
        buf[(u32)sl - (u32)path] = 0;
        k2.s = buf;
        k2.i = -1;
        int nc = t->nc;
        Key* r = func_0067B5B0(&k2, t->ckeys, nc, 8, (void*)func_00288FC0);
        func_0028DF20(buf);
        if (r) {
        buf = func_0028DEF0(func_00681AF0(path) + 1, D_007CB7F8, 0x2D3);
        if (!buf) {
            func_006819D8(path, D_007CB808);
        } else {
            func_006819D8(buf, path);
            func_006819D8(path, func_00681700(path, '/') + 1);
            func_0028DF20(buf);
        }
        return func_00289450(path, &t->kids[r->i], out);
        }
        return 0;
    }
    k1.s = path;
    k1.i = -1;
    int n = t->n;
    Key* r = func_0067B5B0(&k1, t->keys, n, 8, (void*)func_00288FC0);
    if (r) {
        if (out) *out = (int)t->keys[r->i].s;
        return t->vals[r->i];
    }
    return 0;
}
