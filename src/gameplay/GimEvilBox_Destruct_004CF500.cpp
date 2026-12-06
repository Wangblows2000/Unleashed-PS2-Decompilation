#include "common.h"
extern "C" u8 D_0085C6D0[];
extern "C" u8 D_0085C700[];
extern "C" u8 D_0084A2C0[];
extern s32 D_00873948;
extern char* D_00873944;
extern s32 D_00873950;
extern s8 D_0087394C;
extern "C" void func_004CFB50(void*);
extern "C" void func_004CFA50(void*);
extern "C" void func_004CF7A0(void*);
extern "C" void func_000FAF80(void*);
extern "C" u8 D_008986F0[];
extern "C" void NNTexList_Destruct(void*, int);
extern "C" void NNModel_Destruct(void*, int);
extern "C" void Gimmick_Destruct(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" void* GimEvilBox_Destruct(char* t, s16 f) {
    if (t) {
        *(void**)(t + 0x1C) = D_0085C6D0;
        *(void**)(t + 0x48) = D_0085C700;
        func_004CFB50(t);
        func_004CFA50(t);
        func_004CF7A0(t);
        int n = D_00873948 - 1;
        D_00873948 = n;
        if (D_00873944) {
            if (n == 0) {
                *(u16*)(D_00873944 + 4) |= 1;
                D_00873944 = 0;
            }
        }
        if (*(u8*)(t + 0x170)) {
            int c = D_00873950;
            if (c > 0) {
                c--;
                D_00873950 = c;
                if (c == 0) {
                    func_000FAF80(D_008986F0);
                    D_0087394C = 0;
                }
                t[0x170] = 0;
            }
        }
        char* q;
        q = t + 0x220;
        if (q) {
            q = t + 0x240; if (q) *(void**)(t + 0x24C) = D_0084A2C0;
            q = t + 0x230; if (q) *(void**)(t + 0x23C) = D_0084A2C0;
        }
        q = t + 0x1F0; if (q) *(void**)(t + 0x1FC) = D_0084A2C0;
        NNTexList_Destruct(t + 0x1C8, -1);
        NNModel_Destruct(t + 0x1A8, -1);
        Gimmick_Destruct(t, 0);
        if (f > 0) func_000D6BF0(t);
    }
    return t;
}
/* GimEvilBox_Destruct was func_004CF500 (address 0x004CF500); evidence: analysis/naming/names.csv */
