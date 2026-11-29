#include "common.h"
extern "C" {
void func_00681230(void*, const char*);
void func_0067ECC8(void*, int, int);
int func_00681AF0(const char*);
void func_0067EB10(void*, const char*, int);
extern const char D_00815C50[];
void func_00504460(char* s, const char* str) {
    if (str == 0) {
        func_00681230(s + 0x10, D_00815C50);
        func_0067ECC8(s + 0x14, 0, 0xC);
        return;
    }
    int n = func_00681AF0(str);
    if (n >= 0x10) {
        func_0067EB10(s + 0x10, str, 0x10);
    } else {
        func_0067EB10(s + 0x10, str, n);
        func_0067ECC8(s + n + 0x10, 0, 0x10 - n);
    }
    s[0x1F] = 0;
}
}
