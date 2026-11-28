#include "common.h"
extern "C" void func_0011AAD0(void* p, u64 v);
extern "C" int func_00119400(void* p, int v);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" int func_001F4B60(U* x) {
    int ret = 0;
    int k = *(int*)((char*)x + 4);
    if (k == 0x08000040 || k == 0x0A000020 || k == 0x08000010) {
        func_0011AAD0(D_00872F70, x->b);
        ret = func_00119400(D_00872F70, -1);
        func_00119B60(D_00872F70, 1);
    }
    return ret;
}
