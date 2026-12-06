#include "common.h"
extern "C" void sq_pushobject(void* p, u64 v);
extern "C" int sq_getinstanceup(void* p, int v, int* r, int a);
extern "C" void func_0011AC80(void* p);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" int func_001F56B0(U* x, int a) {
    int r;
    sq_pushobject(D_00872F70, x->b);
    if (sq_getinstanceup(D_00872F70, -1, &r, a) < 0) {
        func_0011AC80(D_00872F70);
        r = 0;
    }
    func_00119B60(D_00872F70, 1);
    return r;
}
