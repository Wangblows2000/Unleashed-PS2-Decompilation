#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    virtual ~C_00866548() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_0097FB88[];
extern "C" u8 D_0097FB78[];
extern "C" char* func_00164070();
extern "C" void func_00164090(s32 a);
extern "C" char* func_002EF640();
extern "C" C_00866548 func_00922820(char* s);
extern "C" void func_00921750(char* s, C_00866548* v, s32 n, f32 k);
extern "C" s32 func_00921960(char* s, C_00866548* v, f32 k);
extern "C" s32 func_00922850(char* s, f32 k);
extern "C" C_00866548 func_008D0250(void* a, void* b);
extern "C" void func_0092C160(char* s, s32 a, s32 b, s32 c, s32 d, f32 e);
extern "C" void func_0092AC70(char* s, void* st);
extern "C" void EnmFireMaster_CStateChase_vfunc05_ENM_NIGH(s32 a) {
    char* s = func_00164070();
    func_00164090(a);
    a = (s32)*(f32*)(func_002EF640() + 0x14);
    f32 k = *(f32*)(func_002EF640() + 0xC);
    C_00866548 v = func_00922820(s);
    func_00921750(s, &v, a, k);
    if (func_00921960(s, &v, *(f32*)(func_002EF640() + 0x1C)) == 0) {
        func_008D0250(s + 0xCD0, D_007C2DD0);
        func_0092C160(s, 0x1C, 1, 0, 0, 0.2f);
        func_0092AC70(s, D_0097FB88);
        return;
    }
    if (func_00922850(s, *(f32*)(s + 0x9EC)) == 0) {
        func_0092AC70(s, D_0097FB78);
        return;
    }
}
