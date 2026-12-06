#include "common.h"
struct M10 { char b[16]; } __attribute__((aligned(16)));
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void BasicString_Concat(void* d, void* a, void* b);
extern "C" void func_000D2760(void* d, s32 f);
extern "C" s32 func_000FE040(void* a, void* b);
extern char D_00801DE8[];
extern "C" s32 func_004A37E0(char* self, s32 idx, s32 key, void* a3) {
    M10 l2, l1;
    func_000DCC90(&l1, D_00801DE8);
    BasicString_Concat(&l2, a3, &l1);
    func_000D2760(&l1, -1);
    char* base = self + idx * 0xC0;
    for (s32 j = 0; j < 3; j++) {
        char* e = base + (j << 6);
        if (*(s32*)(e + 0x268) == key && *(s32*)(e + 0x264) == 2) {
            s32 r = func_000FE040(e + 0x26C, (*(u32*)&l2 & 1) ? *(void**)(l2.b + 8) : (void*)(l2.b + 1));
            func_000D2760(&l2, -1);
            return r;
        }
    }
    func_000D2760(&l2, -1);
    return -1;
}
