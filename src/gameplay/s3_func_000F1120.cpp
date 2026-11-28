#include "common.h"
extern "C" void func_000F1170(char*);
extern "C" void func_000FD460(char*, int, int, int, int);
extern "C" void func_000F1120(char* s, int v) {
    func_000F1170(s);
    func_000FD460(s + 0x7B0, v + 0xCAD, 9, 0, 0);
    *(int*)(s + 0x7DC) = v;
}
