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
extern "C" void func_000F98C0(void* d, const void* s);
extern "C" void func_000D6BF0(void* p);
struct Str {
    u32 w0;
    u32 sz;
    char* data;
    Str(const void* s) { func_000F98C0(this, s); }
    ~Str() { if (w0 & 1) func_000D6BF0(data); }
};
struct CC_Message_MsgLeaveEventCollision {
    char pad[0xC];
    virtual ~CC_Message_MsgLeaveEventCollision();
    char pad2[0x28 - 0x10];
    CC_Message_MsgLeaveEventCollision(const Str& a, const Str& b);
};
struct boost_detail_sp_counted_impl_p_Message_MsgLeaveEventCollision : boost_detail_sp_counted_base {
    CC_Message_MsgLeaveEventCollision* px_;
    boost_detail_sp_counted_impl_p_Message_MsgLeaveEventCollision(CC_Message_MsgLeaveEventCollision* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgLeaveEventCollision();
};
extern "C" void func_000E9D30(void* pn, CC_Message_MsgLeaveEventCollision* p, CC_Message_MsgLeaveEventCollision* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CC_Message_MsgLeaveEventCollision* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgLeaveEventCollision(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    CC_Message_MsgLeaveEventCollision* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_Message_MsgLeaveEventCollision* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgLeaveEventCollision_MakeSharedPtr(const void* a, const void* b) {
    HeapStack_Push(2);
    CC_Message_MsgLeaveEventCollision* p = new CC_Message_MsgLeaveEventCollision(Str(a), Str(b));
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgLeaveEventCollision_MakeSharedPtr was func_001FCCA0 (address 0x001FCCA0); evidence: analysis/naming/names.csv */
