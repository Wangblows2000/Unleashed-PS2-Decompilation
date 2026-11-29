#include "common.h"
extern "C" void func_003E0920(char* p);
extern "C" void func_003E0910(char* p) { *(u8*)(p + 0x928) = 1; func_003E0920(p); }
