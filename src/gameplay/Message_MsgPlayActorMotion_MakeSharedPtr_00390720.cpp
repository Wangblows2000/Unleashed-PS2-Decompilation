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
struct Message_MsgPlayActorMotion : CMessageTypeSet {
    int x, y;
    Message_MsgPlayActorMotion(int p, int q) { y = q; x = p; }
    virtual ~Message_MsgPlayActorMotion();
};
struct boost_detail_sp_counted_impl_p_Message_MsgPlayActorMotion : boost_detail_sp_counted_base {
    Message_MsgPlayActorMotion* px_;
    boost_detail_sp_counted_impl_p_Message_MsgPlayActorMotion(Message_MsgPlayActorMotion* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgPlayActorMotion();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgPlayActorMotion* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgPlayActorMotion_MakeSharedPtr(R* t, int a, int b) {
    HeapStack_Push(2);
    Message_MsgPlayActorMotion* o = new Message_MsgPlayActorMotion(a, b);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgPlayActorMotion(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgPlayActorMotion_MakeSharedPtr was func_00390720 (address 0x00390720); evidence: analysis/naming/names.csv */
