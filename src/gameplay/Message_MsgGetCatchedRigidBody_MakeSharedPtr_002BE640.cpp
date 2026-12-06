#include "common.h"
extern "C" {
void HeapStack_Push(s32 n);
void HeapStack_Pop();
void* func_000D6BD0(u32 n);
void func_000D6BF0(void* p);
}
class CMessage {
public:
    s32 f0; char p4[8];
    CMessage() : f0(0) {}
    virtual ~CMessage();
};
class CMessageTypeGet : public CMessage { public: CMessageTypeGet() {} virtual ~CMessageTypeGet(); };
class Message_MsgGetCatchedRigidBody : public CMessageTypeGet { public: s32 f10; Message_MsgGetCatchedRigidBody() : f10(0) {} virtual ~Message_MsgGetCatchedRigidBody(); };
typedef Message_MsgGetCatchedRigidBody T;
class boost_detail_sp_counted_base {
public:
    long use; long weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base();
    virtual void dispose() = 0;
};
class boost_detail_sp_counted_impl_p_Message_MsgGetCatchedRigidBody : public boost_detail_sp_counted_base { public: T* p; boost_detail_sp_counted_impl_p_Message_MsgGetCatchedRigidBody(T* x) : p(x) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetCatchedRigidBody(); virtual void dispose(); };
class std_exception { public: std_exception() {} virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_bad_alloc& e);
struct SP { T* px; boost_detail_sp_counted_base* pn; };
extern "C" void func_000E9D30(boost_detail_sp_counted_base** pn, T* a, T* b);
extern "C" void Message_MsgGetCatchedRigidBody_MakeSharedPtr(SP* sp) {
    HeapStack_Push(2);
    T* p = new T;
    HeapStack_Pop();
    sp->px = p;
    sp->pn = 0;
    sp->pn = new boost_detail_sp_counted_impl_p_Message_MsgGetCatchedRigidBody(p);
    if (sp->pn == 0) {
        delete p;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&sp->pn, p, p);
}
/* Message_MsgGetCatchedRigidBody_MakeSharedPtr was func_002BE640 (address 0x002BE640); evidence: analysis/naming/names.csv */
