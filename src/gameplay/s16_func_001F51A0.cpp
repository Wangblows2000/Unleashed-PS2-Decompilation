#include "common.h"
extern "C" void func_0011AAD0(void* p, u64 v);
extern "C" void func_00116CB0(void* p, int v);
extern "C" int func_0011A500(void* p, int v);
extern "C" void func_001192E0(void* p, int v, int* r);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" int func_001F51A0(U* x, int a) {
    int r = 0;
    func_0011AAD0(D_00872F70, x->b);
    func_00116CB0(D_00872F70, a);
    int ok = (func_0011A500(D_00872F70, -2) < 0) ^ 1;
    if (ok) {
        func_001192E0(D_00872F70, -1, &r);
        func_00119B60(D_00872F70, 1);
    }
    func_00119B60(D_00872F70, 1);
    return r;
}
