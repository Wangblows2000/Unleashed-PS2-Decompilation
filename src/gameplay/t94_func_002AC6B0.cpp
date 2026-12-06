#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_00852840[];
extern "C" char D_0084A2C0[];
extern "C" char D_007C2DD0[];
extern "C" void CPyramidBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
struct CC_001FE690 { char pad[0x10]; CC_001FE690(); };
struct CC_001FE960 { char pad[0x10]; CC_001FE960(int); };
extern "C" int func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" char* CVector_Construct40(char* s) {
    CPyramidBase_Construct(s);
    *(void**)(s + 0x128) = D_00852840;
    *(void**)(s + 0x15C) = D_0084A2C0;
    func_001F94C0(s + 0x150);
    *(void**)(s + 0x16C) = D_0084A2C0;
    func_001F94C0(s + 0x160);
    *(void**)(s + 0x17C) = D_0084A2C0;
    func_001F94C0(s + 0x170);
    *(void**)(s + 0x18C) = D_0084A2C0;
    func_001F94C0(s + 0x180);
    *(void**)(s + 0x19C) = D_0084A2C0;
    func_001F94C0(s + 0x190);
    *(int*)(s + 0x130) = 0;
    *(int*)(s + 0x134) = 0;
    *(int*)(s + 0x138) = 0;
    func_000DB420(s + 0x150, D_007C2DD0);
    func_000DB420(s + 0x160, D_007C2DD0);
    func_000DB420(s + 0x170, D_007C2DD0);
    func_000DB420(s + 0x180, D_007C2DD0);
    *(int*)(s + 0x140) = 0;
    s[0x1A0] = 0;
    s[0x1A1] = 0;
    s[0x1A2] = 0;
    s[0x1A3] = 0;
    *(int*)(s + 0x124) = func_001FEE70(CC_001FE690(), CC_001FE960(8));
    return s;
}
/* CVector_Construct40 was func_002AC6B0 (address 0x002AC6B0); evidence: analysis/naming/names.csv */
