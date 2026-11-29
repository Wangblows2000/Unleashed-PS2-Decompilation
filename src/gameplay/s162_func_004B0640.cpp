#include "common.h"
extern "C" char D_00802DF8[];
extern "C" s16 D_00802D20[];
extern "C" void func_00681230(char* d, const char* s);
extern "C" s16 func_004BDD20();
extern "C" s16 func_004BE280();
extern "C" void func_000FD460(void* p, int a, int b, int c, int d);
static inline s16 sabs(s16 x) { if (x < 0) x = -x; return x; }
static inline s16 calc(char* s) {
    s16 d = sabs(D_00802D20[*(s16*)(s + 0x678)] - *(s16*)(s + 0x664));
    return *(s16*)(s + 0x66A) + d * 12;
}
extern "C" void func_004B0640(char* s, int a) {
    char buf[4] = "";
    func_00681230(buf, D_00802DF8);
    s16 r = 1;
    if (*(u8*)(s + 0x60D)) {
        if (*(s16*)(s + 0x678) != 3) r = calc(s);
        else r = calc(s) + 1;
    } else {
        s16 st = *(s16*)(s + 0x678);
        if (st == 1) r = func_004BDD20();
        else if (st == 3) r = func_004BE280() + 1;
    }
    if (a == -1) {
        int k = -1;
        switch (*(s16*)(s + 0x678)) {
        case 0:
        case 1:
        case 2:
            k = r + 0x30;
            break;
        case 3:
            k = r + 0x5F;
            break;
        }
        if (k > 0) func_000FD460(s + 0x288, k, 8, 0, 0);
    }
}
