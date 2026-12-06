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
struct CMessageTypeGet : CMessage {
    CMessageTypeGet() {}
    virtual ~CMessageTypeGet();
};
struct Message_MsgGetLightSpeedDashPosition : CMessageTypeGet {
    u32 unk10;
    u32 unk14;
    u32 unk18;
    Message_MsgGetLightSpeedDashPosition(u32 a, u32 b, u32 c) : unk10(a), unk14(b), unk18(c) {}
    virtual ~Message_MsgGetLightSpeedDashPosition();
};
struct boost_detail_sp_counted_impl_p_Message_MsgGetLightSpeedDashPosition : boost_detail_sp_counted_base {
    Message_MsgGetLightSpeedDashPosition* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetLightSpeedDashPosition(Message_MsgGetLightSpeedDashPosition* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetLightSpeedDashPosition();
};
extern "C" void func_000E9D30(void* pn, Message_MsgGetLightSpeedDashPosition* p, Message_MsgGetLightSpeedDashPosition* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgGetLightSpeedDashPosition* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgGetLightSpeedDashPosition(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgGetLightSpeedDashPosition* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgGetLightSpeedDashPosition* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgGetLightSpeedDashPosition_MakeSharedPtr(u32 a, u32 b, u32 c) {
    HeapStack_Push(2);
    Message_MsgGetLightSpeedDashPosition* p = new Message_MsgGetLightSpeedDashPosition(a, b, c);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgGetLightSpeedDashPosition_MakeSharedPtr was func_001E9700 (address 0x001E9700); evidence: analysis/naming/names.csv */
