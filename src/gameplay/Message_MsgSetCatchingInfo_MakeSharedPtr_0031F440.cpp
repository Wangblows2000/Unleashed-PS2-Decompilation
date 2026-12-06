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
struct B0 { int z; int pad[2]; virtual ~B0() {} };
struct CMessage { int z; int pad[2]; CMessage() : z(0) {} virtual ~CMessage() {} };
struct CMessageTypeSet : CMessage { virtual ~CMessageTypeSet() {} };
struct Message_MsgSetCatchingInfo : CMessageTypeSet { int v; int pad2[2]; Message_MsgSetCatchingInfo(int s) : v(s) {} virtual ~Message_MsgSetCatchingInfo() {} };
struct boost_detail_sp_counted_impl_p_Message_MsgSetCatchingInfo : boost_detail_sp_counted_base {
    Message_MsgSetCatchingInfo* px_;
    boost_detail_sp_counted_impl_p_Message_MsgSetCatchingInfo(Message_MsgSetCatchingInfo* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetCatchingInfo() {}
};
extern "C" void func_000E9D30(void* pn, Message_MsgSetCatchingInfo* p, Message_MsgSetCatchingInfo* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgSetCatchingInfo* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgSetCatchingInfo(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    Message_MsgSetCatchingInfo* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgSetCatchingInfo* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgSetCatchingInfo_MakeSharedPtr(int s) { HeapStack_Push(2); Message_MsgSetCatchingInfo* p = new Message_MsgSetCatchingInfo(s); HeapStack_Pop(); return UnkSharedPtr(p); }
/* Message_MsgSetCatchingInfo_MakeSharedPtr was func_0031F440 (address 0x0031F440); evidence: analysis/naming/names.csv */
