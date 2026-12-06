#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void* func_000D6BD0(int);
extern "C" void* Message_MsgResetForRestartStage_Construct(void*, int);
extern "C" void HeapStack_Pop();
extern "C" void func_000F15F0(void*, void*);
extern "C" void func_000F1570(void* s, int* a) {
    HeapStack_Push(2);
    void* p = func_000D6BD0(0x14);
    if (p) p = Message_MsgResetForRestartStage_Construct(p, *a != 0);
    HeapStack_Pop();
    func_000F15F0(s, p);
}
