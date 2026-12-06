#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void* func_000D6BD0(int);
extern "C" void* func_000F1530(void*, int);
extern "C" void HeapStack_Pop();
extern "C" void func_000F1380(void*, void*);
extern "C" void func_000F1300(void* s, int* a) {
    HeapStack_Push(2);
    void* p = func_000D6BD0(0x14);
    if (p) p = func_000F1530(p, *a != 0);
    HeapStack_Pop();
    func_000F1380(s, p);
}
