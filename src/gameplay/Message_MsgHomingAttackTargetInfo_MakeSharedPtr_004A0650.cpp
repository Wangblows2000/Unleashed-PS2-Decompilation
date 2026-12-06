#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
struct CMessage {
    int a; char pad[8];
    CMessage() : a(0) {}
    virtual ~CMessage();
};
struct CMessageTypeSet : CMessage {
    CMessageTypeSet() {}
    virtual ~CMessageTypeSet();
};
extern "C" void func_001F9760(void*, const void*);
struct CVector {
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct Message_MsgHomingAttackTargetInfo : CMessageTypeSet {
    int k; int pad14[3];
    CVector v;
    Message_MsgHomingAttackTargetInfo(int p, const CVector& q) : k(p), v(q) {}
    virtual ~Message_MsgHomingAttackTargetInfo();
};
struct boost_detail_sp_counted_impl_p_Message_MsgHomingAttackTargetInfo : boost_detail_sp_counted_base {
    Message_MsgHomingAttackTargetInfo* px_;
    boost_detail_sp_counted_impl_p_Message_MsgHomingAttackTargetInfo(Message_MsgHomingAttackTargetInfo* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgHomingAttackTargetInfo();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgHomingAttackTargetInfo* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgHomingAttackTargetInfo_MakeSharedPtr(R* t, const int* a, const CVector* b) {
    HeapStack_Push(2);
    Message_MsgHomingAttackTargetInfo* o = new Message_MsgHomingAttackTargetInfo(*a, *b);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgHomingAttackTargetInfo(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgHomingAttackTargetInfo_MakeSharedPtr was func_004A0650 (address 0x004A0650); evidence: analysis/naming/names.csv */
