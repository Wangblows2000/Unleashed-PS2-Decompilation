#include "common.h"
class UnkVirt_0027D8B0 { public: virtual void v0(int); virtual void v1(int); virtual void v2(int); virtual void v3(int); virtual void v4(int); virtual void v5(int); virtual void v6(int); virtual void v7(int); virtual void v8(int); virtual void v9(int); virtual void v10(int); virtual void v11(int); virtual void v12(int); virtual void v13(int); virtual void v14(int); virtual void v15(int); virtual void v16(int); virtual void v17(int); virtual void v18(int); virtual void v19(int); virtual void v20(int); virtual void v21(int); virtual void v22(int); virtual void v23(int); virtual void v24(int); virtual void v25(int); virtual void v26(int); virtual void v27(int); virtual void v28(int); virtual void v29(int); virtual void v30(int); virtual void v31(int); virtual void v32(int); virtual void v33(int); virtual void v34(int); virtual void v35(int); virtual void v36(int); };
extern "C" s32 D_0075E27C[];
extern "C" u32 func_00680488();
extern "C" void func_0027DB80(void*, int, int);
extern "C" void func_0027D8B0(char* s, int k, f32 t) {
    if (k == 4) {
        k = (func_00680488() & 3) + 1;
    } else if (k == 3) {
        k = (func_00680488() & 1) + 3;
    }
    *(int*)(s + 8) = D_0075E27C[k];
    *(u8*)(s + 0xC) = 0;
    *(u8*)(s + 0xD) = 0;
    *(u8*)(s + 0xE) = 1;
    *(u8*)(s + 0xF) = 0;
    func_0027DB80(s, *(int*)(s + 8), 0);
    (*(UnkVirt_0027D8B0**)(s + 0x14))->v36(0x12);
    *(f32*)(s + 4) = t;
    *(f32*)s = t;
}
