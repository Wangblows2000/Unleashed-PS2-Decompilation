#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" {
void func_000D15C0(const std_exception& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
void* func_000D6BD0(unsigned int n);
}
void* operator new(unsigned int n) { return func_000D6BD0(n); }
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
struct Message_MsgGetRestartInfo : CMessageTypeGet {
    u8 unk10;
    u32 unk14;
    Message_MsgGetRestartInfo() : unk10(0), unk14(0) {}
    virtual ~Message_MsgGetRestartInfo();
};
struct boost_detail_sp_counted_impl_p_Message_MsgGetRestartInfo : boost_detail_sp_counted_base {
    Message_MsgGetRestartInfo* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetRestartInfo(Message_MsgGetRestartInfo* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetRestartInfo();
};
extern "C" void func_000E9D30(void* pn, Message_MsgGetRestartInfo* p, Message_MsgGetRestartInfo* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgGetRestartInfo* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgGetRestartInfo(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgGetRestartInfo* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgGetRestartInfo* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgGetRestartInfo_MakeSharedPtr() {
    HeapStack_Push(2);
    Message_MsgGetRestartInfo* p = new Message_MsgGetRestartInfo();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgGetRestartInfo_MakeSharedPtr was func_0029A370 (address 0x0029A370); evidence: analysis/naming/names.csv */
