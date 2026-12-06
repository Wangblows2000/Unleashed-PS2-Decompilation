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
struct Message_MsgYouGoOutFromSwitchID : CMessageTypeSet {
    u32 unk10;
    u32 unk14;
    u8 padx[0x18 - 0x18];
    Message_MsgYouGoOutFromSwitchID(u32 a, u32 b) : unk10(a), unk14(b) {}
    virtual ~Message_MsgYouGoOutFromSwitchID();
};
struct boost_detail_sp_counted_impl_p_Message_MsgYouGoOutFromSwitchID : boost_detail_sp_counted_base {
    Message_MsgYouGoOutFromSwitchID* px_;
    boost_detail_sp_counted_impl_p_Message_MsgYouGoOutFromSwitchID(Message_MsgYouGoOutFromSwitchID* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgYouGoOutFromSwitchID();
};
extern "C" void func_000E9D30(void* pn, Message_MsgYouGoOutFromSwitchID* p, Message_MsgYouGoOutFromSwitchID* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgYouGoOutFromSwitchID* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgYouGoOutFromSwitchID(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgYouGoOutFromSwitchID* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgYouGoOutFromSwitchID* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgYouGoOutFromSwitchID_MakeSharedPtr(const u32& a, const u32& b) {
    HeapStack_Push(2);
    Message_MsgYouGoOutFromSwitchID* p = new Message_MsgYouGoOutFromSwitchID(a, b);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgYouGoOutFromSwitchID_MakeSharedPtr was func_00363E60 (address 0x00363E60); evidence: analysis/naming/names.csv */
