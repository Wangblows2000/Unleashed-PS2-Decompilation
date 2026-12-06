#include "common.h"
struct boost_detail_sp_counted_base_RAYBIRD {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base_RAYBIRD() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base_RAYBIRD() {}
};
struct std_exception_RAYBIRD {
    virtual ~std_exception_RAYBIRD() {}
};
struct std_bad_alloc_RAYBIRD : std_exception_RAYBIRD {
};
extern "C" {
void func_000D15C0(const std_exception_RAYBIRD& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
struct CVector_RAYBIRD {
    u32 unk0[3];
    CVector_RAYBIRD(const CVector_RAYBIRD& in);
    virtual ~CVector_RAYBIRD() {}
};
extern "C" void func_001F9760(CVector_RAYBIRD* out, const CVector_RAYBIRD* in);
inline CVector_RAYBIRD::CVector_RAYBIRD(const CVector_RAYBIRD& in) {
    func_001F9760(this, &in);
}
struct CC_0098BE40 {
    u32 unk0[3];
    CC_0098BE40(s32 a, CVector_RAYBIRD v);
    virtual ~CC_0098BE40();
    u8 tail[0x40 - 0x10];
};
struct boost_detail_sp_counted_impl_p_Message_MsgDamageSuccess_RAYBIRD : boost_detail_sp_counted_base_RAYBIRD {
    CC_0098BE40* px_;
    boost_detail_sp_counted_impl_p_Message_MsgDamageSuccess_RAYBIRD(CC_0098BE40* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgDamageSuccess_RAYBIRD();
};
extern "C" void func_0098B880(void* pn, CC_0098BE40* p, CC_0098BE40* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base_RAYBIRD* pi_;
    UnkSharedCount(CC_0098BE40* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgDamageSuccess_RAYBIRD(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc_RAYBIRD());
        }
    }
};
struct UnkSharedPtr {
    CC_0098BE40* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_0098BE40* p) : px(p), pn(p) { func_0098B880(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0098BC60(const s32& a, const CVector_RAYBIRD& v) {
    HeapStack_Push(2);
    CC_0098BE40* p = new CC_0098BE40(a, v);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
