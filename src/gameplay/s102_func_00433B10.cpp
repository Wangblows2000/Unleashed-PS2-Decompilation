#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class CMessage { public: int x; char pad[8]; virtual ~CMessage() {} };
class Message_MsgGetFrontDirection : public CMessage { public: void* p; Message_MsgGetFrontDirection(void* q) { x = 0; p = q; } virtual ~Message_MsgGetFrontDirection() {} };
class Z { public: char pad[0x1C];  virtual void v0(void*); virtual void v1(void*); virtual void v2(void*); virtual void v3(void*); virtual void v4(void*); virtual void v5(void*); virtual void v6(void*); virtual void v7(void*); virtual void v8(void*); virtual void v9(void*); virtual void v10(void*); virtual void v11(void*); virtual void v12(void*); virtual void v13(void*); virtual void v14(void*); virtual void v15(void*); virtual void v16(void*); virtual void v17(void*); virtual void v18(void*); virtual void v19(void*); virtual void v20(void*); virtual void v21(void*); virtual void v22(void*); virtual void v23(void*); virtual void v24(void*); virtual void v25(void*); virtual void v26(void*); virtual void v27(void*); virtual void v28(void*); virtual void v29(void*); virtual void v30(void*); virtual void v31(void*); virtual void v32(void*); virtual void v33(void*); virtual void v34(void*); virtual void v35(void*); virtual void v36(void*); virtual void v37(void*); virtual void v38(void*); virtual void v39(void*); virtual void v40(void*); virtual void v41(void*); virtual void v42(void*); virtual void v43(void*); virtual void v44(void*); virtual void v45(void*); virtual void v46(void*); virtual void v47(void*); virtual void v48(void*); };
extern "C" void* D_00872F48;
extern "C" char D_007C2DD0[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9760(void* d, void* s);
extern "C" Z* func_001ED790(void* a, int b, int c);
extern "C" int func_00433B10(char* self) {
    CVector v;
    func_001F9760(&v, D_007C2DD0);
    Z* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        Message_MsgGetFrontDirection f(&v);
        o->v47(&f);
    }
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
