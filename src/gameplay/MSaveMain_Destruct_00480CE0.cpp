#include "common.h"
extern "C" u8 D_0085A670[];
extern "C" u8 D_0085A6C0[];
extern "C" void* D_0087381C;
extern "C" void func_000E1FE0(int);
extern "C" void func_00480D90(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void CMessageActor_Destruct(void*, int);
extern "C" void MObjectSq_DeletingDestruct(void*, int);
extern "C" void func_000D6BF0(void*);
struct O { void* vt; char pad[0x30]; void* vt2; char pad2[0x18]; void* f50; };
extern "C" O* MSaveMain_Destruct(O* p, s16 flag) {
    if (p) {
        p->vt = D_0085A670;
        p->vt2 = D_0085A6C0;
        if (D_0087381C == p) D_0087381C = 0;
        func_000E1FE0(0);
        func_00480D90(p->f50, 1);
        func_000FD0C0((char*)p + 0x54, -1);
        CMessageActor_Destruct((char*)p + 0xC, 0);
        MObjectSq_DeletingDestruct(p, 0);
        if (flag > 0) func_000D6BF0(p);
    }
    return p;
}
/* MSaveMain_Destruct was func_00480CE0 (address 0x00480CE0); evidence: analysis/naming/names.csv */
