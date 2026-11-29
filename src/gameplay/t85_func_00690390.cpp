#include "common.h"
// For each of n entries calls func_0068E520(self->+0x60, arr[i], ...) with a sequence of fallbacks
// (TENTATIVE); entry sel uses a swapped first pair. Data symbols are .data objects (likely strings).
extern "C" char D_0082E990[];
extern "C" char D_0082E998[];
extern "C" char D_0082E9B0[];
extern "C" char D_0082E9C0[];
extern "C" s32 func_0068E520(void* a, u32 b, char* c, char* d, s32 e);
extern "C" void func_00690390(char* self, u32* arr, u32 n, u32 sel) {
    for (u32 i = 0; i < n; i++) {
        if (i == sel) {
            if (!func_0068E520(*(void**)(self + 0x60), arr[i], D_0082E998, D_0082E9C0, 1)) goto fb;
            continue;
        } else {
            if (func_0068E520(*(void**)(self + 0x60), arr[i], D_0082E9C0, D_0082E998, 1)) continue;
        }
    fb:
        if (func_0068E520(*(void**)(self + 0x60), arr[i], D_0082E990, D_0082E998, 1)) continue;
        func_0068E520(*(void**)(self + 0x60), arr[i], D_0082E9B0, D_0082E998, 1);
    }
}
