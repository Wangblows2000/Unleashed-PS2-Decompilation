#include "common.h"
#pragma auto_inline on
#pragma inline_depth(8)
#pragma inline_recursion(on)
struct S36N { char pad[0x1C]; S36N* next; char pad2[0x54-0x20]; u8 flag; };
extern "C" void func_001227D0(S36N* n) {
    n->flag = 1;
    if (n->next) func_001227D0(n->next);
}
