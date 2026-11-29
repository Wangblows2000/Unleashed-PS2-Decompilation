#include "common.h"
struct M40 { char b[0x40]; };
extern "C" void func_001F8A30(void* d, void* s);
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_005188F0(void* d, void* s);
extern "C" void func_00202230(void* d, void* s);
extern "C" void func_002AEB60(char* s) {
    M40 t;
    func_001F8A30(&t, s + 0x70);
    func_001FA490(s + 0x20, &t);
    func_005188F0(s + 0x20, s + 0x60);
    if (*(void**)(s + 0xC)) func_00202230(*(void**)(s + 0xC), s + 0x20);
}
