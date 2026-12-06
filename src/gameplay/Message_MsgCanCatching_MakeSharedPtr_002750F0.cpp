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
struct Message_MsgCanCatching : CMessageTypeGet {
    u32 unk10;
    u32 unk14;
    Message_MsgCanCatching() : unk10(0), unk14(1) {}
    virtual ~Message_MsgCanCatching();
};
struct boost_detail_sp_counted_impl_p_Message_MsgCanCatching : boost_detail_sp_counted_base {
    Message_MsgCanCatching* px_;
    boost_detail_sp_counted_impl_p_Message_MsgCanCatching(Message_MsgCanCatching* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgCanCatching();
};
extern "C" void func_000E9D30(void* pn, Message_MsgCanCatching* p, Message_MsgCanCatching* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgCanCatching* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgCanCatching(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgCanCatching* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgCanCatching* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgCanCatching_MakeSharedPtr() {
    HeapStack_Push(2);
    Message_MsgCanCatching* p = new Message_MsgCanCatching();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgCanCatching_MakeSharedPtr was func_002750F0 (address 0x002750F0); evidence: analysis/naming/names.csv */
