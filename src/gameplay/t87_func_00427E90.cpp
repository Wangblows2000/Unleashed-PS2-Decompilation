#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
struct CMessage {
    int a; char pad[8];
    CMessage() : a(0) {}
    virtual ~CMessage();
};
struct CMessageTypeSet : CMessage {
    CMessageTypeSet() {}
    virtual ~CMessageTypeSet();
};
struct Q { f32 x, y, z, w; };
struct Message_MsgSetRotation : CMessageTypeSet {
    f32 x, y, z, w;
    Message_MsgSetRotation(const Q& q) : x(q.x), y(q.y), z(q.z), w(q.w) {}
    virtual ~Message_MsgSetRotation();
};
struct boost_detail_sp_counted_impl_p_Message_MsgSetRotation : boost_detail_sp_counted_base {
    Message_MsgSetRotation* px_;
    boost_detail_sp_counted_impl_p_Message_MsgSetRotation(Message_MsgSetRotation* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetRotation();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgSetRotation* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgSetRotation_MakeSharedPtr(R* t, const Q* a) {
    HeapStack_Push(2);
    Message_MsgSetRotation* o = new Message_MsgSetRotation(*a);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgSetRotation(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgSetRotation_MakeSharedPtr was func_00427E90 (address 0x00427E90); evidence: analysis/naming/names.csv */
