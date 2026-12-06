#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_0017D770(void*);
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class CMessage { public: int a; char pad[8]; virtual ~CMessage() {} };
class CMessageTypeSet : public CMessage { public: virtual ~CMessageTypeSet() {} };
struct B2_00432490 { int a; int n; void* d; ~B2_00432490() { func_0017D770(this); if (d) func_000D6BF0(d); } };
struct B1_00432490 : B2_00432490 { ~B1_00432490() {} };
struct M_00432490 : B1_00432490 { ~M_00432490() {} };
class Message_MsgHitTrickJump : public CMessageTypeSet {
public:
    M_00432490 m;
    int pad1C;
    CVector v20, v30, v40, v50;
    virtual ~Message_MsgHitTrickJump();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
Message_MsgHitTrickJump::~Message_MsgHitTrickJump() {}
