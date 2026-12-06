#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class W { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a); };
extern "C" int D_00872F94;
extern "C" f32 D_00870654;
extern "C" CVector func_00431A10(void* t);
extern "C" int func_001F81F0(const CVector& v, f32 f);
extern "C" void GimSonicCannon_SendMsgExternalTakeOn(void* t);
extern "C" W* func_001090D0(void* t, int i);
extern "C" void func_00431C50(void* t, int a);
extern "C" void func_00431000(char* t) {
    if (func_001F81F0(func_00431A10(t), D_00870654)) {
        GimSonicCannon_SendMsgExternalTakeOn(t);
        func_001090D0(t, 0)->v3(D_00872F94);
        func_001090D0(t, 1)->v3(D_00872F94);
        func_00431C50(t, 1);
        *(u8*)(t + 0x22C) = 1;
        *(u8*)(t + 0x22D) = 0;
    }
}
