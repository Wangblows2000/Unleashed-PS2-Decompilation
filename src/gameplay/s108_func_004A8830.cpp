#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F97A0(W*, C_0084A2C0*);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C50D0(void*, int, W*);
extern "C" u8 D_00874A00[];
extern "C" u8 D_00898380[];
struct M { u8 f; char p[3]; void* q; };
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void GimSonicDGFeeler_vfunc03(char* s) {
    W w;
    C_0084A2C0 a = func_001F9D00(s + 0xC0);
    func_001F97A0(&w, &a);
    int h = *(int*)(s + 0x1B4);
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898380);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    M* m = D_00873264;
    if (m) {
        if (m->f) {
            if (m->q) func_002C50D0(m->q, h, &w);
        }
    }
}
/* GimSonicDGFeeler_vfunc03 was func_004A8830 (address 0x004A8830); evidence: analysis/naming/names.csv */
