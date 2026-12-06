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
void func_001F9760(void* d, const void* s);
}
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
} __attribute__((aligned(16)));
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
struct Message_MsgHitJumpSelector : CMessageTypeSet {
    CVector v10;
    CVector v20;
    f32 f30;
    u8 p34[0xC];
    CVector v40;
    f32 f50;
    u8 b54;
    u32 x58;
    u8 p5C[4];
    Message_MsgHitJumpSelector(const CVector& a, const CVector& b, f32 c, const CVector& d, f32 e, u8 f, u32 g)
        : v10(a), v20(b), f30(c), v40(d), f50(e), b54(f), x58(g) {}
    virtual ~Message_MsgHitJumpSelector();
};
struct boost_detail_sp_counted_impl_p_Message_MsgHitJumpSelector : boost_detail_sp_counted_base {
    Message_MsgHitJumpSelector* px_;
    boost_detail_sp_counted_impl_p_Message_MsgHitJumpSelector(Message_MsgHitJumpSelector* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgHitJumpSelector();
};
extern "C" void func_000E9D30(void* pn, Message_MsgHitJumpSelector* p, Message_MsgHitJumpSelector* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgHitJumpSelector* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgHitJumpSelector(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgHitJumpSelector* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgHitJumpSelector* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgHitJumpSelector_MakeSharedPtr(const CVector& a, const CVector& b, const f32& c, const CVector& d, const f32& e, const u8& f, const u32& g) {
    HeapStack_Push(2);
    Message_MsgHitJumpSelector* o = new Message_MsgHitJumpSelector(a, b, c, d, e, f, g);
    HeapStack_Pop();
    return UnkSharedPtr(o);
}
/* Message_MsgHitJumpSelector_MakeSharedPtr was func_00400DB0 (address 0x00400DB0); evidence: analysis/naming/names.csv */
