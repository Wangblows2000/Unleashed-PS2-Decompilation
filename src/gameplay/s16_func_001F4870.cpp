#include "common.h"
extern "C" void func_0011AAD0(void* p, u64 v);
extern "C" void func_001174D0(void* p, int v);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" void func_001F4870(U* x, U* y) {
    if (*(int*)((char*)x + 4) == 0x08000040) {
        func_0011AAD0(D_00872F70, x->b);
        func_0011AAD0(D_00872F70, y->b);
        func_001174D0(D_00872F70, -2);
        func_00119B60(D_00872F70, 1);
    }
}
