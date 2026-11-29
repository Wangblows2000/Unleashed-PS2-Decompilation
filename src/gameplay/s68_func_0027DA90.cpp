#include "common.h"
class UnkVirtA_0027DA90 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); };
class UnkVirtB_0027DA90 { public: virtual void v0(int); virtual void v1(int); virtual void v2(int); virtual void v3(int); virtual void v4(int); virtual void v5(int); virtual void v6(int); virtual void v7(int); virtual void v8(int); virtual void v9(int); virtual void v10(int); virtual void v11(int); virtual void v12(int); virtual void v13(int); virtual void v14(int); virtual void v15(int); virtual void v16(int); virtual void v17(int); virtual void v18(int); virtual void v19(int); virtual void v20(int); virtual void v21(int); virtual void v22(int); virtual void v23(int); virtual void v24(int); virtual void v25(int); virtual void v26(int); virtual void v27(int); virtual void v28(int); virtual void v29(int); virtual void v30(int); virtual void v31(int); virtual void v32(int); virtual void v33(int); virtual void v34(int); virtual void v35(int); virtual void v36(int); };
extern "C" UnkVirtA_0027DA90* D_00872CAC;
extern "C" s32 D_0087F7B0[16];
extern "C" void func_0027DB80(void*, int, int);
extern "C" void func_0027DA90(char* s, int a, int b) {
    if (a == b) {
        func_0027DB80(s, a, 1);
        func_0027DB80(s, a, 4);
        *(u8*)(s + 0xD) = 1;
        D_00872CAC->v10();
        if (D_0087F7B0[0] == 0x28) {
            (*(UnkVirtB_0027DA90**)(s + 0x14))->v36(0x31);
        } else {
            (*(UnkVirtB_0027DA90**)(s + 0x14))->v36(0x13);
        }
    } else {
        func_0027DB80(s, a, 2);
        func_0027DB80(s, a, 5);
        *(u8*)(s + 0xD) = 0;
        (*(UnkVirtB_0027DA90**)(s + 0x14))->v36(0x14);
    }
    *(u8*)(s + 0xC) = 1;
}
