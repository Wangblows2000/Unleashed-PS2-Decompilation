#include "common.h"
extern "C" {
int sceGsSyncPath(int, int);
void func_00671E10();
void func_00509160(void*);
void func_00500E10(void*);
void func_004FF820(void*);
void func_004FFC00(void*);
void func_00537170(int);
void func_005381F0(int);
extern int D_00873B00;
struct S116G { char pad[0x30]; u16 a[4]; };
void PS2Skeleton_vfunc10(char* s) {
    u16* t = (u16*)(s + 0x30);
    if (sceGsSyncPath(0, 0) < 0) func_00671E10();
    if (t[3] == 1) func_00509160(s + 0x1505);
    func_00500E10(s);
    if (t[3] == 0) func_004FF820(s); else func_004FFC00(s);
    if (t[3] == 0) func_00509160(s + 0x1505);
    *(int*)(s + 0x1500) += 1;
    func_00537170(0);
    func_005381F0(D_00873B00);
}
}
/* PS2Skeleton_vfunc10 was func_00500D50 (address 0x00500D50); evidence: analysis/naming/names.csv */
