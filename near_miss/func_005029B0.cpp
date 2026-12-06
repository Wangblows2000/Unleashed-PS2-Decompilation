// near miss: 21/31, original keeps &D_008A4618 in base register; C folds each load
#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" void CAnalysisPadBase_vfunc03(void* p);
extern "C" void func_005030E0(void* p);
extern "C" s32 func_0053A0B0(void* p);
extern "C" s32 func_0066E298(s32 a, s32 b);
extern "C" const V3 D_008A4618;
struct S {
    char pad0[0x260];
    V3 v;
    char pad26C[0x288 - 0x26C];
    s32 n288;
    s32 n28C;
};
extern "C" void CAnalysisPad_vfunc03(S* s) {
    func_005030E0(s);
    if (func_0053A0B0(&s->v)) {
        if (func_0066E298(s->n288, s->n28C) == 1) {
            s->v = D_008A4618;
        }
    }
    CAnalysisPadBase_vfunc03(s);
}
/* CAnalysisPad_vfunc03 was func_005029B0 (address 0x005029B0); evidence: analysis/naming/names.csv */
