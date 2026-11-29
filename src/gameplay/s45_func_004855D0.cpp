#include "common.h"
extern "C" char D_007FE890[];
extern "C" void func_00461AC0(void* p);
extern "C" void func_005BAE50(char* a, int* b);
extern "C" void* func_001090D0(void* p, int a);
extern "C" void* func_001EFA50(void* p);
extern "C" void func_005F4090(void* a, int b, long c);
extern "C" void func_004855D0(void* t) {
    volatile long l;
    volatile int i;
    func_00461AC0(t);
    i = 0;
    func_005BAE50(D_007FE890, (int*)&i);
    l = 1;
    void* o = func_001EFA50(func_001090D0(t, 0));
    int ii = i;
    long ll = l;
    func_005F4090(o, ii, ll);
}
