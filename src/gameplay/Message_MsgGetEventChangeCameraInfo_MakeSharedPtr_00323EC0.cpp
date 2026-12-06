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
struct Message_MsgGetEventChangeCameraInfo : CMessageTypeGet { int a; int b; int c; Message_MsgGetEventChangeCameraInfo(int q, int r) : a(0), b(q), c(r) {} virtual ~Message_MsgGetEventChangeCameraInfo() {} };
struct boost_detail_sp_counted_impl_p_Message_MsgGetEventChangeCameraInfo : boost_detail_sp_counted_base {
    Message_MsgGetEventChangeCameraInfo* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetEventChangeCameraInfo(Message_MsgGetEventChangeCameraInfo* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetEventChangeCameraInfo() {}
};
extern "C" void func_000E9D30(void* pn, Message_MsgGetEventChangeCameraInfo* p, Message_MsgGetEventChangeCameraInfo* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgGetEventChangeCameraInfo* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgGetEventChangeCameraInfo(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    Message_MsgGetEventChangeCameraInfo* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgGetEventChangeCameraInfo* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgGetEventChangeCameraInfo_MakeSharedPtr(int* q, int r) { HeapStack_Push(2); Message_MsgGetEventChangeCameraInfo* p = new Message_MsgGetEventChangeCameraInfo(*q, r); HeapStack_Pop(); return UnkSharedPtr(p); }
/* Message_MsgGetEventChangeCameraInfo_MakeSharedPtr was func_00323EC0 (address 0x00323EC0); evidence: analysis/naming/names.csv */
