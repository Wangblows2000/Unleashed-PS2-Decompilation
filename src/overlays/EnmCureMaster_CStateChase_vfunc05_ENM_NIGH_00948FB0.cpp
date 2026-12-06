#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_0097F648[];
extern "C" u8 D_0097F638[];
extern "C" char* func_00164070();
extern "C" void func_00164090(s32 a);
extern "C" char* func_002EF9B0();
extern "C" CVector_ENM_NIGH func_00922820(char* s);
extern "C" void func_00921750(char* s, CVector_ENM_NIGH* v, s32 n, f32 k);
extern "C" s32 func_00921960(char* s, CVector_ENM_NIGH* v, f32 k);
extern "C" s32 func_00922850(char* s, f32 k);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_0091D790(char* s, s32 a, s32 b, s32 c, s32 d, f32 e);
extern "C" void func_0091CB80(char* s, void* st);
extern "C" void EnmCureMaster_CStateChase_vfunc05_ENM_NIGH(s32 a) {
    char* s = func_00164070();
    func_00164090(a);
    a = (s32)*(f32*)(func_002EF9B0() + 0x14);
    f32 k = *(f32*)(func_002EF9B0() + 0xC);
    CVector_ENM_NIGH v = func_00922820(s);
    func_00921750(s, &v, a, k);
    if (func_00921960(s, &v, *(f32*)(func_002EF9B0() + 0x1C)) == 0) {
        func_008D0250(s + 0xCD0, D_007C2DD0);
        func_0091D790(s, 0x1C, 1, 0, 0, 0.2f);
        func_0091CB80(s, D_0097F648);
        return;
    }
    if (func_00922850(s, *(f32*)(s + 0x9EC)) == 0) {
        func_0091CB80(s, D_0097F638);
        return;
    }
}
