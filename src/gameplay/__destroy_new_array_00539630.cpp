#include "common.h"
extern "C" void func_000D6C10(void* p);
typedef void (*DtorFn)(char*, s32);
extern "C" void __destroy_new_array(char* p, s32 flag) {
    if (p) {
        if (flag) {
            DtorFn d = *(DtorFn*)(p - 0x8);
            u32 size = *(u32*)(p - 0x10);
            u32 i = 0;
            u32 n = *(u32*)(p - 0xC);
            char* q = p + size * n;
            if (n) { do { q -= size; d(q, -1); } while (++i < n); }
        }
        func_000D6C10(p - 0x10);
    }
}
/* __destroy_new_array was func_00539630 (address 0x00539630); name from config/symbols.txt (MW runtime). */
