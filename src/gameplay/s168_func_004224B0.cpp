#include "common.h"
struct T { s8 v; };
extern "C" void func_00421A30(void* p, int a, int b, T c);
extern "C" void func_004224B0(char* s, int a, int b) { T t = {0}; func_00421A30(*(void**)(s + 0x4C), a, b, t); }
