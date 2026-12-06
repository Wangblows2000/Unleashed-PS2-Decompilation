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
struct A3 {
    u32 a[3];
    A3() { u32* p = a; for (unsigned int i = 0; i < 3; i++) p[i] = 0; }
};
struct Message_MsgDamage : CMessageTypeSet {
    u32 unk10;
    u32 unk14;
    CVector v20;
    CVector v30;
    CVector v40;
    A3 arr;
    Message_MsgDamage(u32 a, const CVector& p, const CVector& q, const CVector& r)
        : unk10(a), unk14(1), v20(p), v30(q), v40(r) {}
    virtual ~Message_MsgDamage();
};
struct boost_detail_sp_counted_impl_p_Message_MsgDamage : boost_detail_sp_counted_base {
    Message_MsgDamage* px_;
    boost_detail_sp_counted_impl_p_Message_MsgDamage(Message_MsgDamage* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgDamage();
};
extern "C" void func_000E9D30(void* pn, Message_MsgDamage* p, Message_MsgDamage* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgDamage* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgDamage(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgDamage* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgDamage* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgDamage_MakeSharedPtr_5(const u32& a, const CVector& p, const CVector& q, const CVector& r) {
    HeapStack_Push(2);
    Message_MsgDamage* o = new Message_MsgDamage(a, p, q, r);
    HeapStack_Pop();
    return UnkSharedPtr(o);
}
/* Message_MsgDamage_MakeSharedPtr_5 was func_00256BF0 (address 0x00256BF0); evidence: analysis/naming/names.csv */
