#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop();
extern "C" void func_001FA490(void*, const void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class boost_detail_sp_counted_base {
public:
    s64 use_count_;
    s64 weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base();
    virtual void dispose();
    void add_ref_copy() { ++use_count_; }
};
struct SP0 { void* px; boost_detail_sp_counted_base* pn; };
struct SPC {
    void* px; boost_detail_sp_counted_base* pn;
    SPC(const SPC& o) : px(o.px), pn(o.pn) { if (pn) pn->add_ref_copy(); }
};
struct M { f32 m[16]; M(const M& o) { func_001FA490(this, &o); } };
class CMessage { public: s32 x0; char pad4[8]; CMessage() : x0(0) {} virtual ~CMessage(); };
class CMessageTypeSet : public CMessage { public: CMessageTypeSet() {} virtual ~CMessageTypeSet(); };
class Message_MsgHit2DPath : public CMessageTypeSet {
public:
    SPC sp; s32 x18; s32 x1C; M m; s32 x60; char pad64[0xC];
    Message_MsgHit2DPath(const SPC& a, s32 b, s32 c, const M& mm, s32 d) : sp(a), x18(b), x1C(c), m(mm), x60(d) {}
    virtual ~Message_MsgHit2DPath();
};
typedef Message_MsgHit2DPath T;
class boost_detail_sp_counted_impl_p_Message_MsgHit2DPath : public boost_detail_sp_counted_base { public: T* px; boost_detail_sp_counted_impl_p_Message_MsgHit2DPath(T* p) : px(p) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgHit2DPath(); };
class std_exception { public: std_exception() {} virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_exception&);
extern "C" void func_000E9D30(boost_detail_sp_counted_base**, T*, T*);
struct SP {
    T* px; boost_detail_sp_counted_base* pn;
    SP(T* p) : px(p), pn(0) {
        pn = new boost_detail_sp_counted_impl_p_Message_MsgHit2DPath(p);
        if (pn == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
        func_000E9D30(&pn, p, p);
    }
};
extern "C" SP Message_MsgHit2DPath_MakeSharedPtr(const SPC& a, const s32& b, const s32& c, const M& m, const s32& d) {
    HeapStack_Push(2);
    T* p = new T(a, b, c, m, d);
    HeapStack_Pop();
    return SP(p);
}
/* Message_MsgHit2DPath_MakeSharedPtr was func_00231BF0 (address 0x00231BF0); evidence: analysis/naming/names.csv */
