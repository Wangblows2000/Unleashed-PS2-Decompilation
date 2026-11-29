#include "common.h"
extern "C" char* func_000FD9C0(void*, s32);
extern "C" s32 func_00682150(void*, void*);
extern "C" void* D_007637A0[4];
extern "C" void func_00406C90(char* self, void* key) {
    if (*(void**)self) {
        s32 cnt = 0;
        s32 i = 0;
        do {
            s32 j = 0;
            s32* slot = (s32*)(self + i * 4 + 0x10);
            *slot = -1;
            void** tp = D_007637A0 + i;
            goto t1;
        b1:
            if (func_00682150(*(void**)(func_000FD9C0(*(void**)self, j) + 8), key)) {
                if (func_00682150(*(void**)(func_000FD9C0(*(void**)self, j) + 8), *tp)) {
                    *slot = j;
                    cnt++;
                    goto nexti;
                }
            }
            j++;
        t1:
            if (j < *(s32*)(self + 0xC)) goto b1;
        nexti:
            i++;
        } while (i < 4);
        if (cnt == 4) {
            *(s32*)(self + 0x1D8) = 4;
        } else {
            s32 k = 0;
            *(s32*)(self + 0x10) = -1;
            goto t2;
        b2:
            if (func_00682150(*(void**)(func_000FD9C0(*(void**)self, k) + 8), key)) {
                *(s32*)(self + 0x10) = k;
                *(s32*)(self + 0x1D8) = 1;
                return;
            }
            k++;
        t2:
            if (k < *(s32*)(self + 0xC)) goto b2;
            *(s32*)(self + 0x1D8) = 0;
        }
    }
}
