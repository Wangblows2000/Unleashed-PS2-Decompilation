#include "common.h"
extern "C" int func_000E1FB0(char*);
extern "C" char* func_0020EBD0(char*, int);
extern "C" char* func_000E18A0(char* s, int i, int a) {
    if (func_000E1FB0(s)) return func_0020EBD0(s + i * 0x300, a);
    return s + 0xC04;
}
