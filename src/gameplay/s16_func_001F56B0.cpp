#include "common.h"
extern "C" void func_0011AAD0(void* p, u64 v);
extern "C" int func_001199F0(void* p, int v, int* r, int a);
extern "C" void func_0011AC80(void* p);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" int func_001F56B0(U* x, int a) {
    int r;
    func_0011AAD0(D_00872F70, x->b);
    if (func_001199F0(D_00872F70, -1, &r, a) < 0) {
        func_0011AC80(D_00872F70);
        r = 0;
    }
    func_00119B60(D_00872F70, 1);
    return r;
}
