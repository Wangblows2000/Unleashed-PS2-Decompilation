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
struct Message_MsgDisplayInvisible : CMessageTypeSet {
    u8 f;
    Message_MsgDisplayInvisible(bool p) { f = p; }
    virtual ~Message_MsgDisplayInvisible();
};
struct boost_detail_sp_counted_impl_p_Message_MsgDisplayInvisible : boost_detail_sp_counted_base {
    Message_MsgDisplayInvisible* px_;
    boost_detail_sp_counted_impl_p_Message_MsgDisplayInvisible(Message_MsgDisplayInvisible* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgDisplayInvisible();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgDisplayInvisible* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgDisplayInvisible_MakeSharedPtr(R* t, const int* a) {
    HeapStack_Push(2);
    Message_MsgDisplayInvisible* o = new Message_MsgDisplayInvisible(*a != 0);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgDisplayInvisible(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgDisplayInvisible_MakeSharedPtr was func_00390280 (address 0x00390280); evidence: analysis/naming/names.csv */
