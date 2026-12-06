#include "common.h"
extern "C" u8 D_008562B0[], D_008562E0[], D_00890F50[];
extern "C" s32 D_0087344C;
extern "C" s8 D_00873448;
struct O { char pad[0x1C]; void* v1; char pad2[0x48 - 0x20]; void* v2; u8 f4c; char pad3[3]; void* p; };
extern "C" void CVector_Destruct76(void* p, int n);
extern "C" void func_000FAF80(void* p);
extern "C" void CMessageActor_Destruct(void* p, int n);
extern "C" void TObject_Destruct(void* p, int n);
extern "C" void func_000D6BF0(void* p);
extern "C" O* CsdDisp_Destruct(O* o, short f) {
    if (o) {
        o->v1 = D_008562B0;
        o->v2 = D_008562E0;
        CVector_Destruct76(o->p, 1);
        if (o->f4c) {
            if (D_0087344C > 0) {
                D_0087344C = D_0087344C - 1;
                if (D_0087344C == 0) {
                    func_000FAF80(D_00890F50);
                    D_00873448 = 0;
                }
                o->f4c = 0;
            }
        }
        CMessageActor_Destruct((char*)o + 0x20, 0);
        TObject_Destruct(o, 0);
        if (f > 0) func_000D6BF0(o);
    }
    return o;
}
/* CsdDisp_Destruct was func_003B4060 (address 0x003B4060); evidence: analysis/naming/names.csv */
