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
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    char b[0x40];
    M40(const M40& o) { func_001FA490(this, &o); }
};
struct SPc {
    void* px;
    boost_detail_sp_counted_base* pi;
    SPc(const SPc& o) : px(o.px), pi(o.pi) { if (pi != 0) ++pi->use_count_; }
};
struct Trip { u8 a; f32 b; u8 c; f32 d; u8 e; f32 f; Trip(const Trip& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f) {} };
struct Message_MsgHitGrindPath : CMessageTypeSet {
    SPc sp;
    u32 x18;
    u32 x1C;
    M40 m;
    Trip t;
    u32 x78;
    u8 p7C[4];
    Message_MsgHitGrindPath(const SPc& a, u32 b, u32 c, M40 d, const Trip& e, u32 f)
        : sp(a), x18(b), x1C(c), m(d), t(e), x78(f) {}
    virtual ~Message_MsgHitGrindPath();
};
struct boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath : boost_detail_sp_counted_base {
    Message_MsgHitGrindPath* px_;
    boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath(Message_MsgHitGrindPath* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath();
};
extern "C" void func_000E9D30(void* pn, Message_MsgHitGrindPath* p, Message_MsgHitGrindPath* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(Message_MsgHitGrindPath* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    Message_MsgHitGrindPath* px;
    UnkSharedCount pn;
    UnkSharedPtr(Message_MsgHitGrindPath* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr Message_MsgHitGrindPath_MakeSharedPtr(const SPc& a, const u32& b, const u32& c, const M40& d, const Trip& e, const u32& f) {
    HeapStack_Push(2);
    Message_MsgHitGrindPath* o = new Message_MsgHitGrindPath(a, b, c, d, e, f);
    HeapStack_Pop();
    return UnkSharedPtr(o);
}
/* Message_MsgHitGrindPath_MakeSharedPtr was func_00232960 (address 0x00232960); evidence: analysis/naming/names.csv */
