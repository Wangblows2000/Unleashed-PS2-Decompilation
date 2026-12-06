#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void* func_000D6BD0(int);
extern "C" void* Message_MsgResetForRestartStageBeforeSet_Construct(void*, int);
extern "C" void HeapStack_Pop();
extern "C" void func_000F1380(void*, void*);
extern "C" void SendMsgResetForRestartStageBeforeSet(void* s, int* a) {
    HeapStack_Push(2);
    void* p = func_000D6BD0(0x14);
    if (p) p = Message_MsgResetForRestartStageBeforeSet_Construct(p, *a != 0);
    HeapStack_Pop();
    func_000F1380(s, p);
}
/* SendMsgResetForRestartStageBeforeSet was func_000F1300 (address 0x000F1300); evidence: analysis/naming/names.csv */
