#include "common.h"
extern "C" void func_000F98C0(void* p, int v);
extern "C" void func_001F9760(void* p, int v);
extern "C" u8 D_0084A630[];
extern "C" u8 D_0084A640[];
extern "C" u8 D_0084F180[];
extern "C" u8 D_0084A2C0[];
extern "C" void* Message_MsgHitRigidBody_Construct(char* p, int a, int b, int c) {
    *(void**)(p + 0xC) = D_0084A630;
    *(int*)p = 0;
    *(void**)(p + 0xC) = D_0084A640;
    *(void**)(p + 0xC) = D_0084F180;
    func_000F98C0(p + 0x10, a);
    func_000F98C0(p + 0x1C, b);
    *(void**)(p + 0x3C) = D_0084A2C0;
    func_001F9760(p + 0x30, c);
    return p;
}
/* Message_MsgHitRigidBody_Construct was func_001F0A30 (address 0x001F0A30); evidence: analysis/naming/names.csv */
