#include "common.h"
extern "C" void HeapStack_Push(s32 n);
extern "C" void HeapStack_Pop();
class CC_000F98C0 {
public:
    u32 f0;
    u32 f4;
    char* p;
    CC_000F98C0(const CC_000F98C0& o);
    ~CC_000F98C0() { if (f0 & 1) operator delete(p); }
};
class CC_Message_MsgHitRigidBody {
public:
    char pad[0xC];
    virtual ~CC_Message_MsgHitRigidBody();
    char pad10[0x30];
    CC_Message_MsgHitRigidBody(CC_000F98C0 a, CC_000F98C0 b, void* c);
};
class boost_detail_sp_counted_base {
public:
    long use;
    long weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base();
};
class boost_detail_sp_counted_impl_p_Message_MsgHitRigidBody : public boost_detail_sp_counted_base {
public:
    CC_Message_MsgHitRigidBody* p;
    boost_detail_sp_counted_impl_p_Message_MsgHitRigidBody(CC_Message_MsgHitRigidBody* q) : p(q) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgHitRigidBody();
};
class std_exception { public: std_exception() {} virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_bad_alloc& e);
struct SCT {
    boost_detail_sp_counted_base* pi;
    SCT(CC_Message_MsgHitRigidBody* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_Message_MsgHitRigidBody(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
extern "C" void func_000E9D30(SCT* c, CC_Message_MsgHitRigidBody* a, CC_Message_MsgHitRigidBody* b);
struct SPT {
    CC_Message_MsgHitRigidBody* px;
    SCT pn;
    SPT(CC_Message_MsgHitRigidBody* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" SPT Message_MsgHitRigidBody_MakeSharedPtr(const CC_000F98C0& a, const CC_000F98C0& b, void* c) {
    HeapStack_Push(2);
    CC_Message_MsgHitRigidBody* p = new CC_Message_MsgHitRigidBody(a, b, c);
    HeapStack_Pop();
    return SPT(p);
}
/* Message_MsgHitRigidBody_MakeSharedPtr was func_001F07B0 (address 0x001F07B0); evidence: analysis/naming/names.csv */
