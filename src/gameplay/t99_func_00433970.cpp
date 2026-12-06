#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_004325A0(void*, const void*);
extern "C" void CVector_Construct(void*, const void*);
struct M1 {
    char b[0x10];
    M1(const M1& o) { func_004325A0(this, &o); }
};
struct M2 {
    char b[0x10];
    M2(const M2& o) { CVector_Construct(this, &o); }
};
struct CC_CMessageTypeSet {
    char pad[0xC];
    CC_CMessageTypeSet();
    virtual ~CC_CMessageTypeSet();
};
struct Message_MsgHitTrickJump : CC_CMessageTypeSet {
    M1 m1;
    M2 m2, m3, m4, m5;
    f32 f;
    char pad64[0xC];
    Message_MsgHitTrickJump(const M1& a, const M2& b, const M2& c, const M2& d, const M2& e, f32 g)
        : m1(a), m2(b), m3(c), m4(d), m5(e), f(g) {}
    virtual ~Message_MsgHitTrickJump();
};
struct boost_detail_sp_counted_impl_p_Message_MsgHitTrickJump : boost_detail_sp_counted_base {
    Message_MsgHitTrickJump* px_;
    boost_detail_sp_counted_impl_p_Message_MsgHitTrickJump(Message_MsgHitTrickJump* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgHitTrickJump();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgHitTrickJump* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgHitTrickJump_MakeSharedPtr_2(R* t, const M1* a, const M2* b, const M2* c, const M2* d, const M2* e, const f32* g) {
    HeapStack_Push(2);
    Message_MsgHitTrickJump* o = new Message_MsgHitTrickJump(*a, *b, *c, *d, *e, *g);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgHitTrickJump(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgHitTrickJump_MakeSharedPtr_2 was func_00433970 (address 0x00433970); evidence: analysis/naming/names.csv */
