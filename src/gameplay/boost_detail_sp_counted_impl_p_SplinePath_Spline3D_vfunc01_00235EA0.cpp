/*
 * boost_detail_sp_counted_impl_p_SplinePath_Spline3D_vfunc01 -- SLUS_218.46, 0x00235EA0, 76 bytes. Names are placeholders.
 * p = *(self+0x18). If p == 0 returns. Else func_00539630(*p, D_00235840); func_000D6BF0(p).
 * TENTATIVE: parameter type and names; meaning of the calls and the data address.
 */
#include "common.h"
extern u8 D_00235840[];
extern "C" void func_00539630(void* a0, void* a1);
extern "C" void func_000D6BF0(void* p);
struct H5Obj235EA0 {
    u8 pad0[0x18];
    void* f18;
};
extern "C" void boost_detail_sp_counted_impl_p_SplinePath_Spline3D_vfunc01(H5Obj235EA0* self) {
    void* p = self->f18;
    if (p == 0) {
        return;
    }
    if (p != 0) {
        func_00539630(*(void**)p, D_00235840);
    }
    func_000D6BF0(p);
}
/* boost_detail_sp_counted_impl_p_SplinePath_Spline3D_vfunc01 was func_00235EA0 (address 0x00235EA0); evidence: analysis/naming/names.csv */
