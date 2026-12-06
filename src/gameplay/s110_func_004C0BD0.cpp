#include "common.h"
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*, int);
extern "C" void func_00222E30(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_0031B510(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" char* func_004C0BD0(char* self, s16 flag) {
    if (self) {
        u16* h = (u16*)(*(char**)(self + 0xB4) + 4);
        *h |= 1;
        char* a = self + 0xCC;
        if (a) CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(*(void**)(self + 0xCC), 1);
        char* b = self + 0xC8;
        if (b) CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(*(void**)(self + 0xC8), 1);
        func_00222E30(self + 0xB8, -1);
        func_000FD0C0(self + 0x88, -1);
        func_000FD0C0(self + 0x5C, -1);
        func_000FD0C0(self + 0x30, -1);
        func_000FD0C0(self + 4, -1);
        func_0031B510(self, -1);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
