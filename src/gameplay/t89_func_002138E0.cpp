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
struct Message_MsgIsBrokenForecast : CMessageTypeGet {
    int x; int y; int z;
    Message_MsgIsBrokenForecast(int p, int q, int r) { x = p; y = q; z = r; }
    virtual ~Message_MsgIsBrokenForecast();
};
struct boost_detail_sp_counted_impl_p_Message_MsgIsBrokenForecast : boost_detail_sp_counted_base {
    Message_MsgIsBrokenForecast* px_;
    boost_detail_sp_counted_impl_p_Message_MsgIsBrokenForecast(Message_MsgIsBrokenForecast* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgIsBrokenForecast();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgIsBrokenForecast* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgIsBrokenForecast_MakeSharedPtr(R* t, int a, const int* b, const int* c) {
    HeapStack_Push(2);
    Message_MsgIsBrokenForecast* o = new Message_MsgIsBrokenForecast(a, *b, *c);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgIsBrokenForecast(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgIsBrokenForecast_MakeSharedPtr was func_002138E0 (address 0x002138E0); evidence: analysis/naming/names.csv */
