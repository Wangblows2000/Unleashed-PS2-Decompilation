#include "common.h"
struct S { char pad[4]; u8 a : 1; u8 b : 1; u8 c : 1; u8 d : 1; char pad2[0x38 - 5]; char o[4]; };
extern "C" int func_00216E60(void* p);
extern "C" int func_004631C0(S* s) {
    if (func_00216E60(s->o) && s->d) return 1;
    return 0;
}
