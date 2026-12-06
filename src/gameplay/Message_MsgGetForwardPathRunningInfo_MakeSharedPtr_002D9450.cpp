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
struct CMessageTypeGet : CMessage {
    CMessageTypeGet() {}
    virtual ~CMessageTypeGet();
};
struct Message_MsgGetForwardPathRunningInfo : CMessageTypeGet {
    int a1, a2, a3, a4, a5;
    Message_MsgGetForwardPathRunningInfo(int p, int q, int r, int s, int t) : a1(p), a2(q), a3(r), a4(s), a5(t) {}
    virtual ~Message_MsgGetForwardPathRunningInfo();
};
struct boost_detail_sp_counted_impl_p_Message_MsgGetForwardPathRunningInfo : boost_detail_sp_counted_base {
    Message_MsgGetForwardPathRunningInfo* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetForwardPathRunningInfo(Message_MsgGetForwardPathRunningInfo* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetForwardPathRunningInfo();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgGetForwardPathRunningInfo* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgGetForwardPathRunningInfo_MakeSharedPtr(R* t, int a, int b, int c, int d, int e) {
    HeapStack_Push(2);
    Message_MsgGetForwardPathRunningInfo* o = new Message_MsgGetForwardPathRunningInfo(a, b, c, d, e);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgGetForwardPathRunningInfo(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgGetForwardPathRunningInfo_MakeSharedPtr was func_002D9450 (address 0x002D9450); evidence: analysis/naming/names.csv */
