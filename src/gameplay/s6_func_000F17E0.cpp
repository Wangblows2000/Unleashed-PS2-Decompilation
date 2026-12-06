#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void* func_000D6BD0(int);
extern "C" void* Message_MsgSetStartTransform_Construct(void*, int, int);
extern "C" void HeapStack_Pop();
extern "C" void func_000F1870(void*, void*);
extern "C" void SendMsgSetStartTransform(void* s, int a, int b) {
    HeapStack_Push(2);
    void* p = func_000D6BD0(0x30);
    if (p) p = Message_MsgSetStartTransform_Construct(p, a, b);
    HeapStack_Pop();
    func_000F1870(s, p);
}
/* SendMsgSetStartTransform was func_000F17E0 (address 0x000F17E0); evidence: analysis/naming/names.csv */
