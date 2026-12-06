#include "common.h"
class UnkVirt_004719A0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32 a, f32 f, s32 b, s32 c);
    char pad2[0x364 - 0x20];
    f32 f364;
    char pad3[0x568 - 0x368];
    u8 b568;
};
extern "C" s32 D_007FD250[];
extern "C" u8 D_007FD330[];
extern "C" u8 D_007FD340[];
extern "C" f32 D_0087073C;
extern "C" void* D_00872F48;
extern "C" UnkVirt_004719A0* func_00164070(void);
extern "C" void func_00475500(void* o, s32 a, s32 b);
extern "C" void* func_001ED970(void* a);
extern "C" void func_003A2060(void* a, void* b);
class CMessage { public: s32 x; char pad[8]; virtual ~CMessage() {} };
class Message_MsgPlayCSD : public CMessage { public: void* p1; void* p2; Message_MsgPlayCSD() { x = 0; p1 = D_007FD330; p2 = D_007FD340; } virtual void v0(); };
extern "C" void func_004719A0(void) {
    UnkVirt_004719A0* o = func_00164070();
    o->v26(D_007FD250[o->b568], 1.0f, 0, 0);
    o->f364 = D_0087073C;
    func_00475500(o, 8, 0);
    Message_MsgPlayCSD loc;
    func_003A2060(func_001ED970(D_00872F48), &loc);
}
