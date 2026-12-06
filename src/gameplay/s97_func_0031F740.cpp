#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void HeapStack_Push(int a);
extern "C" void HeapStack_Pop();
struct CMessage { int z; int pad[2]; CMessage() : z(0) {} virtual ~CMessage() {} };
struct CMessageTypeSet : CMessage { virtual ~CMessageTypeSet() {} };
struct Message_MsgSetYouAreReleased : CMessageTypeSet { int v; int w; u8 b; Message_MsgSetYouAreReleased(int s, int w_, u8 b_) : v(s), w(w_), b(b_) {} virtual ~Message_MsgSetYouAreReleased() {} };
struct boost_detail_sp_counted_impl_p_Message_MsgSetYouAreReleased : boost_detail_sp_counted_base {
    Message_MsgSetYouAreReleased* px_;
    boost_detail_sp_counted_impl_p_Message_MsgSetYouAreReleased(Message_MsgSetYouAreReleased* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetYouAreReleased() {}
};
extern "C" void func_000E9D30(void* pn, Message_MsgSetYouAreReleased* p, Message_MsgSetYouAreReleased* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgSetYouAreReleased* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgSetYouAreReleased(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    Message_MsgSetYouAreReleased* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgSetYouAreReleased* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgSetYouAreReleased_MakeSharedPtr(int s, int* w, u8* b) { HeapStack_Push(2); Message_MsgSetYouAreReleased* p = new Message_MsgSetYouAreReleased(s, *w, *b); HeapStack_Pop(); return UnkSharedPtr(p); }
/* Message_MsgSetYouAreReleased_MakeSharedPtr was func_0031F740 (address 0x0031F740); evidence: analysis/naming/names.csv */
