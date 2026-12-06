#include "common.h"
#ifndef DEF_W13_SP_NEW_HEAP_COMMON
#define DEF_W13_SP_NEW_HEAP_COMMON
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
struct Message_MsgYouGoIntoSwitchID : CMessageTypeSet {
    u32 unk10;
    u32 unk14;
    u8 padx[0x18 - 0x18];
    Message_MsgYouGoIntoSwitchID(u32 a, u32 b) : unk10(a), unk14(b) {}
    virtual ~Message_MsgYouGoIntoSwitchID();
};
struct boost_detail_sp_counted_impl_p_Message_MsgYouGoIntoSwitchID : boost_detail_sp_counted_base {
    Message_MsgYouGoIntoSwitchID* px_;
    boost_detail_sp_counted_impl_p_Message_MsgYouGoIntoSwitchID(Message_MsgYouGoIntoSwitchID* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgYouGoIntoSwitchID();
};
extern "C" void func_000E9D30(void* pn, Message_MsgYouGoIntoSwitchID* p, Message_MsgYouGoIntoSwitchID* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgYouGoIntoSwitchID* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgYouGoIntoSwitchID(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgYouGoIntoSwitchID* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgYouGoIntoSwitchID* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgYouGoIntoSwitchID_MakeSharedPtr(const u32& a, const u32& b) {
    HeapStack_Push(2);
    Message_MsgYouGoIntoSwitchID* p = new Message_MsgYouGoIntoSwitchID(a, b);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgYouGoIntoSwitchID_MakeSharedPtr was func_00363CC0 (address 0x00363CC0); evidence: analysis/naming/names.csv */
