#include "common.h"
#ifndef DEF_W2_SP_NEW_HEAP_COMMON
#define DEF_W2_SP_NEW_HEAP_COMMON
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
extern "C" {
void func_000D15C0(const std_exception& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
#endif
struct CMessage {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage() { unk0 = 0; }
    virtual ~CMessage();
};
struct CMessageTypeSet : CMessage {
    CMessageTypeSet() {}
    virtual ~CMessageTypeSet();
};
struct Message_MsgTakeObject : CMessageTypeSet {
    u32 f10;
    u32 f14;
    Message_MsgTakeObject(u32 a) : f10(a), f14(0) {}
    virtual ~Message_MsgTakeObject();
};
struct boost_detail_sp_counted_impl_p_Message_MsgTakeObject : boost_detail_sp_counted_base {
    Message_MsgTakeObject* px_;
    boost_detail_sp_counted_impl_p_Message_MsgTakeObject(Message_MsgTakeObject* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgTakeObject();
};
extern "C" void func_000E9D30(void* pn, Message_MsgTakeObject* p, Message_MsgTakeObject* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgTakeObject* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgTakeObject(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgTakeObject* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgTakeObject* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_003F0F60(const u32& a) {
    HeapStack_Push(2);
    Message_MsgTakeObject* p = new Message_MsgTakeObject(a);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
