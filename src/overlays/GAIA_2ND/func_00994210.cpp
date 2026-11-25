#include "common.h"
struct S { u8 is_long_flag : 1; u8 size : 7; };
extern "C" void func_00995E20(void* self, u32 pos, u32 n, const char* p);
extern "C" void func_00994210(void* self, const char* p) {
    u32 n;
    if (*(u32*)self & 1) {
        n = *((u32*)self + 1);
    } else {
        n = ((S*)self)->size;
    }
    func_00995E20(self, 0, n, p);
}
