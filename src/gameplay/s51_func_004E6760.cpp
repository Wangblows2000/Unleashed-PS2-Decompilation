#include "common.h"
extern "C" char* func_00164070();
extern "C" void func_001856E0(void*, int);
extern "C" void func_00191E00(void*);
extern "C" void func_002D62C0(void*, int);
extern "C" void func_00185C20(void*);
extern "C" void func_004E6760(u8* self) {
    char* o = func_00164070();
    func_001856E0(o, 0x24);
    func_00191E00(o);
    if (self[0x70]) func_002D62C0(o + 0x3FC, 0x14);
    func_00185C20(o);
    func_001856E0(o, 5);
    func_001856E0(o, 0x48);
}
