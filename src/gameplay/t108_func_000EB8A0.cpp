#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" int func_000E77C0(void*);
extern "C" int func_000EBA80(void*);
extern "C" void func_000F0960(void*, int, int);
extern "C" int func_000FD610(void*);
extern "C" void func_000E8D80(void*, int);
extern "C" int func_0010D300(void*);
extern "C" int func_0010D330(void*);
extern "C" int func_000E7D50(void*);
extern "C" int func_0010D470(void*);
extern "C" int func_000E7490(void*);
extern "C" int func_000EB880(void*);
extern "C" void func_000EB8A0(char* self) {
    int n = *(int*)(self + 0x24);
    int h = n / 2;
    if ((n & 1) == 0) {
        int r = h + func_000E77C0(D_0087F7B0);
        if (func_000EBA80(D_0087F7B0) != 0 && h > 0) {
            for (int i = 0; i < 2; i++) {
                int t = *(int*)(self + i * 0x34 + 0x72C);
                if (t != 9 && *(int*)(self + 0x1A8) != t) {
                    r = t;
                    break;
                }
            }
        }
        func_000F0960(self, h, r);
        *(int*)(self + 0x24) += 1;
        return;
    }
    if (func_000FD610(self + h * 0x30 + 0x17C) == 0) return;
    *(int*)(self + 0x24) += 1;
    if (*(int*)(self + 0x24) >= 4) func_000E8D80(self, 6);
    if (func_0010D300(D_0087F7B0) || (func_0010D330(D_0087F7B0) && func_000E7D50(D_0087F7B0) == 1) ||
        func_000E7D50(D_0087F7B0) == 1) {
        if (!func_0010D470(D_0087F7B0) || func_000E7490(D_0087F7B0) == 0x2E) func_000E8D80(self, 6);
    }
    if (func_000EB880(D_0087F7B0)) func_000E8D80(self, 6);
}
