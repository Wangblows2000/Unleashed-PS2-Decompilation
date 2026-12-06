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
struct CMessageTypeGet : CMessage { virtual ~CMessageTypeGet() {} };
struct Message_MsgGetSonicGearMinVelicity : CMessageTypeGet { int b; int c; Message_MsgGetSonicGearMinVelicity(int q, int r) : b(q), c(r) {} virtual ~Message_MsgGetSonicGearMinVelicity() {} };
struct boost_detail_sp_counted_impl_p_Message_MsgGetSonicGearMinVelicity : boost_detail_sp_counted_base {
    Message_MsgGetSonicGearMinVelicity* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetSonicGearMinVelicity(Message_MsgGetSonicGearMinVelicity* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetSonicGearMinVelicity() {}
};
extern "C" void func_000E9D30(void* pn, Message_MsgGetSonicGearMinVelicity* p, Message_MsgGetSonicGearMinVelicity* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgGetSonicGearMinVelicity* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgGetSonicGearMinVelicity(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    Message_MsgGetSonicGearMinVelicity* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgGetSonicGearMinVelicity* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgGetSonicGearMinVelicity_MakeSharedPtr(int* q, int r) { HeapStack_Push(2); Message_MsgGetSonicGearMinVelicity* p = new Message_MsgGetSonicGearMinVelicity(*q, r); HeapStack_Pop(); return UnkSharedPtr(p); }
/* Message_MsgGetSonicGearMinVelicity_MakeSharedPtr was func_0032F1A0 (address 0x0032F1A0); evidence: analysis/naming/names.csv */
