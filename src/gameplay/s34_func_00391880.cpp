#include "common.h"
class UnkVirt_00391880 { public: virtual void v0(s32 a); virtual void v1(s32 a); virtual void v2(s32 a); virtual void v3(s32 a); virtual void v4(s32 a); virtual void v5(s32 a); virtual void v6(s32 a); virtual void v7(s32 a); virtual void v8(s32 a); virtual void v9(s32 a); virtual void v10(s32 a); virtual void v11(s32 a); virtual void v12(s32 a); virtual void v13(s32 a); virtual void v14(s32 a); virtual void v15(s32 a); virtual void v16(s32 a); virtual void v17(s32 a); virtual void v18(s32 a); virtual void v19(s32 a); virtual void v20(s32 a); virtual void v21(s32 a); virtual void v22(s32 a); virtual void v23(s32 a); virtual void v24(s32 a); virtual void v25(s32 a); virtual void v26(s32 a); virtual void v27(s32 a); virtual void v28(s32 a); virtual void v29(s32 a); virtual void v30(s32 a); virtual void v31(s32 a); virtual void v32(s32 a); virtual void v33(s32 a); virtual void v34(s32 a); virtual void v35(s32 a); virtual void v36(s32 a); virtual void v37(s32 a); virtual void v38(s32 a); virtual void v39(s32 a); virtual void v40(s32 a); virtual void v41(s32 a); };
extern "C" UnkVirt_00391880* func_00164070();
extern "C" f32 func_0016E3B0(void* a);
extern "C" void func_00391880(char* t) {
    UnkVirt_00391880* s = func_00164070();
    switch (*(s32*)(t + 0x68)) {
    case 0:
        if (!(func_0016E3B0(s) < 50.0f)) {
            s->v41(3);
            *(s32*)(t + 0x68) = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
}
