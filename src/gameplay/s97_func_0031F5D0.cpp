#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void HeapStack_Push(int a);
extern "C" void HeapStack_Pop();
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_000D2760(void* d, int f);
struct Tmp { char pad[12]; Tmp(void* s) { func_000DCC90(this, s); } ~Tmp() { func_000D2760(this, -1); } };
class CC_001FCC30 { public: char pad[0xC]; virtual ~CC_001FCC30() {} char pad2[0x28 - 0x10]; CC_001FCC30(const Tmp& a, const Tmp& b); };
struct boost_detail_sp_counted_impl_p_Message_MsgHitEventCollision : boost_detail_sp_counted_base {
    CC_001FCC30* px_;
    boost_detail_sp_counted_impl_p_Message_MsgHitEventCollision(CC_001FCC30* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgHitEventCollision() {}
};
extern "C" void func_000E9D30(void* pn, CC_001FCC30* p, CC_001FCC30* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CC_001FCC30* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgHitEventCollision(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    CC_001FCC30* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_001FCC30* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0031F5D0(void* a, void* b) { HeapStack_Push(2); CC_001FCC30* p = new CC_001FCC30(Tmp(a), Tmp(b)); HeapStack_Pop(); return UnkSharedPtr(p); }
