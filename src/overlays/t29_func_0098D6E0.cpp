#include "common.h"
struct boost_detail_sp_counted_base_BEETLE {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base_BEETLE() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base_BEETLE() {}
};
struct std_exception_BEETLE {
    virtual ~std_exception_BEETLE() {}
};
struct std_bad_alloc_BEETLE : std_exception_BEETLE {
};
extern "C" {
void func_000D15C0(const std_exception_BEETLE& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
struct CMessage_BEETLE {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_BEETLE() { unk0 = 0; }
    virtual ~CMessage_BEETLE();
};
struct CMessageTypeSet_BEETLE : CMessage_BEETLE {
    CMessageTypeSet_BEETLE() {}
    virtual ~CMessageTypeSet_BEETLE();
};
struct Message_MsgForwardAutoRunMode_BEETLE : CMessageTypeSet_BEETLE {
    u32 unk10;
    u8 unk14;
    u8 unk15;
    Message_MsgForwardAutoRunMode_BEETLE(u32 a) : unk10(a), unk14(1), unk15(1) {}
    virtual ~Message_MsgForwardAutoRunMode_BEETLE();
};
struct boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_BEETLE : boost_detail_sp_counted_base_BEETLE {
    Message_MsgForwardAutoRunMode_BEETLE* px_;
    boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_BEETLE(Message_MsgForwardAutoRunMode_BEETLE* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_BEETLE();
};
extern "C" void func_0098D640(void* pn, Message_MsgForwardAutoRunMode_BEETLE* p, Message_MsgForwardAutoRunMode_BEETLE* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base_BEETLE* pi_;
    UnkSharedCount(Message_MsgForwardAutoRunMode_BEETLE* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_BEETLE(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc_BEETLE());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgForwardAutoRunMode_BEETLE* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgForwardAutoRunMode_BEETLE* p) : px(p), pn(p) { func_0098D640(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0098D6E0(u32 a) {
    HeapStack_Push(2);
    Message_MsgForwardAutoRunMode_BEETLE* p = new Message_MsgForwardAutoRunMode_BEETLE(a);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
