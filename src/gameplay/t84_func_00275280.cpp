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
struct CMessageTypeGet : CMessage {
    CMessageTypeGet() {}
    virtual ~CMessageTypeGet();
};
struct T84Mat {
    u8 b[0x40];
    T84Mat(const T84Mat& o);
};
extern "C" void func_001FA490(T84Mat* d, const T84Mat* s);
inline T84Mat::T84Mat(const T84Mat& o) { func_001FA490(this, &o); }
extern "C" const T84Mat D_007C2DE0;
struct Message_MsgGetActionInfoEvilAction : CMessageTypeGet {
    u32 f10;
    u8 p14[0xC];
    T84Mat m20;
    u32 f60;
    u8 p64[0xC];
    Message_MsgGetActionInfoEvilAction() : f10(0), m20(D_007C2DE0), f60(0) {}
    virtual ~Message_MsgGetActionInfoEvilAction();
};
struct boost_detail_sp_counted_impl_p_Message_MsgGetActionInfoEvilAction : boost_detail_sp_counted_base {
    Message_MsgGetActionInfoEvilAction* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetActionInfoEvilAction(Message_MsgGetActionInfoEvilAction* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetActionInfoEvilAction();
};
extern "C" void func_000E9D30(void* pn, Message_MsgGetActionInfoEvilAction* p, Message_MsgGetActionInfoEvilAction* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgGetActionInfoEvilAction* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgGetActionInfoEvilAction(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgGetActionInfoEvilAction* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgGetActionInfoEvilAction* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_00275280() {
    HeapStack_Push(2);
    Message_MsgGetActionInfoEvilAction* p = new Message_MsgGetActionInfoEvilAction();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
