#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00898440[];
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" char* func_000E19A0(void* p);
extern "C" void func_004BD9A0(int a);
extern "C" void func_004BDD30(int a);
extern "C" void* func_0040E580();
extern "C" void func_0040E5D0(void* p, int a);
extern "C" void func_004BE290(int a);
static inline char* inst() {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00898440);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline bool ok(char* s) {
    if (*(u8*)(s + 0x618) == 0 && *(u8*)(s + 0x619) == 0) return true;
    return false;
}
extern "C" s16 func_004B1460(char* s) {
    if (*(u8*)(s + 0x612)) {
        char* in = func_000E19A0(inst());
        u32 fl = *(u32*)(in + 8);
        if ((fl & 0x20) && ok(s)) {
            *(s16*)(s + 0x666) = -1;
            *(s16*)(s + 0x668) = -1;
            *(s16*)(s + 0x66A) = 3;
            *(s16*)(s + 0x66C) = -1;
            *(u8*)(s + 0x612) = 0;
            *(u8*)(s + 0x621) = 1;
            *(u8*)(s + 0x620) = 0;
            *(u8*)(s + 0x610) = 1;
            func_004BD9A0(0);
            func_004BDD30(0);
            func_0040E5D0(func_0040E580(), 0);
            func_004BE290(0);
            return -1;
        }
        if (((fl & 0x40) || (*(u32*)(in + 0x10) & 0x40)) && ok(s)) {
            if (--*(s16*)(s + 0x666) < 0) *(s16*)(s + 0x666) = 3;
            *(s16*)(s + 0x668) = -1;
        } else if (((fl & 0x80) || (*(u32*)(in + 0x10) & 0x80)) && ok(s)) {
            if (++*(s16*)(s + 0x666) >= 4) *(s16*)(s + 0x666) = 0;
            *(s16*)(s + 0x668) = -1;
        }
        return *(s16*)(s + 0x666);
    }
    return -1;
}
