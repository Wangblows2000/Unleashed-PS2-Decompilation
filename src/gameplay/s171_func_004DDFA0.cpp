#include "common.h"
struct S4DDFA0 { char pad[0x24]; u8 on; char pad2[0x90 - 0x25]; char sub[4]; };
extern "C" void func_000D9530(void*);
extern "C" void func_004DDFE0(S4DDFA0*, u32, int);
extern "C" void func_004DDFA0(S4DDFA0* s) {
    if (s->on) {
        func_000D9530(s->sub);
        func_004DDFE0(s, 0x80000000, 0);
    }
}
