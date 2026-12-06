#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct Q4 { f32 x, y, z, w; };
extern "C" char D_00859980[];
extern "C" char D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" Q4 D_007C2DB0;
#define SD __attribute__((section(".sdata")))
extern "C" const f32 D_0087218C SD, D_00872190 SD, D_00872194 SD, D_00872198 SD, D_0087219C SD, D_008721A0 SD, D_008721A4 SD;
extern "C" void CPyramidBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_002BD1C0(void*, C_0084A2C0*, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_002BD5D0(void*, int);
struct CC_001FE690 { char pad[0x10]; CC_001FE690(); };
struct CC_001FE960 { char pad[0x10]; CC_001FE960(int); };
extern "C" int func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" char* CPyramidHandle_Construct(char* s) {
    CPyramidBase_Construct(s);
    *(void**)(s + 0x128) = D_00859980;
    *(void**)(s + 0x13C) = D_0084A2C0;
    func_001F94C0(s + 0x130);
    *(void**)(s + 0x15C) = D_0084A2C0;
    func_001F94C0(s + 0x150);
    *(void**)(s + 0x16C) = D_0084A2C0;
    func_001F94C0(s + 0x160);
    func_000DB420(s + 0x130, D_007C2DD0);
    *(Q4*)(s + 0x140) = D_007C2DB0;
    func_000DB420(s + 0x160, D_007C2DD0);
    *(int*)(s + 0x170) = 0;
    *(int*)(s + 0x174) = 0;
    C_0084A2C0 v(0.0f, 0.0f, 0.0f);
    func_002BD1C0(s, &v, D_0087218C, D_00872190, D_00872194, D_00872198, D_0087219C, D_008721A0, D_008721A4);
    func_002BD5D0(s, func_001FEE70(CC_001FE690(), CC_001FE960(0x2D)));
    return s;
}
/* CPyramidHandle_Construct was func_004507E0 (address 0x004507E0); evidence: analysis/naming/names.csv */
