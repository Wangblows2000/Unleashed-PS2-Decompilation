#include "common.h"
struct GsTest {
    u64 ATE : 1; u64 ATST : 3; u64 AREF : 8; u64 AFAIL : 2; u64 DATE : 1; u64 DATM : 1; u64 ZTE : 1; u64 ZTST : 2;
    u64 pad : 45;
};
extern "C" {
extern GsTest D_00768CA8[];
extern s32 D_00873E44;
extern s32 D_00873E40;
extern u8 D_0089EB00[];
void func_00538270(void* p, s32 n, long reg, GsTest v);
s32 func_005381A0(void* p, s32 a, s32 n);
void func_00538210(s32 h);
}
extern "C" void func_00527F50(u32 ate, u32 atst, u32 aref, u32 afail) {
    D_00873E44 = 0;
    D_00768CA8[0].ATE = ate;
    D_00768CA8[0].ATST = atst;
    D_00768CA8[0].AREF = aref;
    D_00768CA8[0].AFAIL = afail;
    s32 i = 0;
    do {
        func_00538270(D_0089EB00, D_00873E44++, 0x47 + i, D_00768CA8[0]);
        i++;
    } while (i < 2);
    D_00873E40 = func_005381A0(D_0089EB00, 0x30, D_00873E44);
    func_00538210(D_00873E40);
}
