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
class CVector {
public:
    f32 x, y, z;
    CVector();
    virtual ~CVector() {}
};
extern "C" void func_001F94C0(CVector* v);
inline CVector::CVector() { func_001F94C0(this); }
struct Message_MsgGetPathPosFrom1DPos : CMessageTypeGet {
    u32 f10;
    u8 p14[0xC];
    CVector v20;
    Message_MsgGetPathPosFrom1DPos() : f10(0) {}
    virtual ~Message_MsgGetPathPosFrom1DPos();
};
struct boost_detail_sp_counted_impl_p_Message_MsgGetPathPosFrom1DPos : boost_detail_sp_counted_base {
    Message_MsgGetPathPosFrom1DPos* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetPathPosFrom1DPos(Message_MsgGetPathPosFrom1DPos* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetPathPosFrom1DPos();
};
extern "C" void func_000E9D30(void* pn, Message_MsgGetPathPosFrom1DPos* p, Message_MsgGetPathPosFrom1DPos* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgGetPathPosFrom1DPos* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgGetPathPosFrom1DPos(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgGetPathPosFrom1DPos* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgGetPathPosFrom1DPos* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgGetPathPosFrom1DPos_MakeSharedPtr() {
    HeapStack_Push(2);
    Message_MsgGetPathPosFrom1DPos* p = new Message_MsgGetPathPosFrom1DPos();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
/* Message_MsgGetPathPosFrom1DPos_MakeSharedPtr was func_002AE0F0 (address 0x002AE0F0); evidence: analysis/naming/names.csv */
