#include "common.h"
extern "C" u8 D_0085A6F0[];
extern "C" u8 D_0085A740[];
extern "C" void* D_00873820;
extern "C" void func_000E1FE0(int);
extern "C" void func_00215B80(int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void CMessageActor_Destruct(void*, int);
extern "C" void MObjectSq_DeletingDestruct(void*, int);
extern "C" void func_000D6BF0(void*);
struct O { void* vt; char pad[0x30]; void* vt2; };
extern "C" O* MAutoSave_Destruct(O* p, s16 flag) {
    if (p) {
        p->vt = D_0085A6F0;
        p->vt2 = D_0085A740;
        if (D_00873820 == p) D_00873820 = 0;
        func_000E1FE0(0);
        func_00215B80(1);
        func_000FD0C0((char*)p + 0x54, -1);
        CMessageActor_Destruct((char*)p + 0xC, 0);
        MObjectSq_DeletingDestruct(p, 0);
        if (flag > 0) func_000D6BF0(p);
    }
    return p;
}
/* MAutoSave_Destruct was func_00481D70 (address 0x00481D70); evidence: analysis/naming/names.csv */
