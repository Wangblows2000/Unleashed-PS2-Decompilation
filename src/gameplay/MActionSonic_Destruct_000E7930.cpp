#include "common.h"
extern "C" {
extern u8 D_0084A6C0[]; extern char* D_00872CE8;
void func_002A6A30(); void func_001FF550(); void func_000D6BF0(void*);
void func_000E7740(char*, int); void func_005396D0(void*, void (*)(), int, int);
void func_000E7800(); void func_000E78A0();
void func_0025A260(char*, int); void func_000FD0C0(char*, int); void func_002DAB90(char*, int);
void func_001157C0(char*, int); void func_001155E0(char*, int); void func_000D85F0(char*, int);
char* MActionSonic_Destruct(char* p, s16 f) {
    if (p) {
        *(void**)p = D_0084A6C0;
        if (D_00872CE8 == p) D_00872CE8 = 0;
        func_002A6A30();
        func_001FF550();
        void* o = *(void**)(p + 0x7E8);
        if (o) { func_000D6BF0(o); *(void**)(p + 0x7E8) = 0; }
        func_000E7740(p + 0x7B0, -1);
        func_005396D0(p + 0x6FC, func_000E7800, 0x34, 3);
        func_0025A260(p + 0x6EC, -1);
        func_000FD0C0(p + 0x6C0, -1);
        func_000FD0C0(p + 0x694, -1);
        func_002DAB90(p + 0x674, -1);
        func_001157C0(p + 0x5B0, -1);
        func_001155E0(p + 0x250, -1);
        func_005396D0(p + 0x17C, func_000E78A0, 0x30, 3);
        func_000FD0C0(p + 0x150, -1);
        func_000FD0C0(p + 0x124, -1);
        func_000FD0C0(p + 0xF8, -1);
        func_000FD0C0(p + 0xCC, -1);
        func_000FD0C0(p + 0xA0, -1);
        func_000FD0C0(p + 0x74, -1);
        func_000D85F0(p, 0);
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
}
/* MActionSonic_Destruct was func_000E7930 (address 0x000E7930); evidence: analysis/naming/names.csv */
