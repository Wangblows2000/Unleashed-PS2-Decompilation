#include "common.h"
extern "C" void func_0028ED40(char*);
extern "C" void func_00281660(char* self) {
    char* o = *(char**)(self + 0xC);
    if (*(u32*)(o + 0x74) & 0x10 || *(u32*)(o + 0x74) & 0x20) {
        *(u32*)(o + 0x74) &= ~0x30u;
        *(u32*)(o + 0x7C) &= ~0x30u;
        *(u32*)(o + 0x7C) &= ~0x200000u;
        *(u32*)(o + 0x7C) &= ~0x80000u;
        func_0028ED40(o);
    }
}
