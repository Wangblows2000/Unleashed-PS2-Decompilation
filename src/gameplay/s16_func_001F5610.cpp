#include "common.h"
extern "C" void sq_pushobject(void* p, u64 v);
extern "C" void sq_pushstring(void* p, int v, int w);
extern "C" int func_0011A500(void* p, int v);
extern "C" void func_00119270(void* p, int v, int* r);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" bool func_001F5610(U* x, int a) {
    int r = 0;
    sq_pushobject(D_00872F70, x->b);
    sq_pushstring(D_00872F70, a, -1);
    int ok = (func_0011A500(D_00872F70, -2) < 0) ^ 1;
    if (ok) {
        func_00119270(D_00872F70, -1, &r);
        func_00119B60(D_00872F70, 1);
    }
    func_00119B60(D_00872F70, 1);
    return r != 0;
}
