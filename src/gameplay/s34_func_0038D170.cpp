#include "common.h"
class CMessage { public: f32 x, y, z; virtual ~CMessage() {} };
class Message_MsgResetVelocity : public CMessage { public: Message_MsgResetVelocity() { x = 0; } virtual ~Message_MsgResetVelocity() {} };
class Q { public: char pad[0x1C]; virtual void v0(void* a); virtual void v1(void* a); virtual void v2(void* a); virtual void v3(void* a); virtual void v4(void* a); virtual void v5(void* a); virtual void v6(void* a); virtual void v7(void* a); virtual void v8(void* a); virtual void v9(void* a); virtual void v10(void* a); virtual void v11(void* a); virtual void v12(void* a); virtual void v13(void* a); virtual void v14(void* a); virtual void v15(void* a); virtual void v16(void* a); virtual void v17(void* a); virtual void v18(void* a); virtual void v19(void* a); virtual void v20(void* a); virtual void v21(void* a); virtual void v22(void* a); virtual void v23(void* a); virtual void v24(void* a); virtual void v25(void* a); virtual void v26(void* a); virtual void v27(void* a); virtual void v28(void* a); virtual void v29(void* a); virtual void v30(void* a); virtual void v31(void* a); virtual void v32(void* a); virtual void v33(void* a); virtual void v34(void* a); virtual void v35(void* a); virtual void v36(void* a); virtual void v37(void* a); virtual void v38(void* a); virtual void v39(void* a); virtual void v40(void* a); virtual void v41(void* a); virtual void v42(void* a); virtual void v43(void* a); virtual void v44(void* a); virtual void v45(void* a); };
extern s32 D_00872F48;
extern "C" s32 func_001ED7D0(s32 a, s32 b, s32 c);
extern "C" Q* func_001ED790(s32 a, s32 b, s32 c);
extern "C" s32 func_0038D170() {
    if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
        Q* q = func_001ED790(D_00872F48, 0, 1);
        if (q) {
            Message_MsgResetVelocity o;
            q->v45(&o);
        }
    }
    return 1;
}
