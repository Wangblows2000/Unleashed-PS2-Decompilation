#include "common.h"
// Creates a shared_ptr to a new Message_MsgPushCameraController built from a shared_ptr copy and a float (TENTATIVE roles).
// The outer Tag local only reproduces the stack slot of the iterator tag (0x6C); TENTATIVE source shape.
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
struct Cnt {
    boost_detail_sp_counted_base* pi_;
    Cnt(const Cnt& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
};
struct SP { void* px; Cnt pn; };
struct Tag { Tag() {} };
struct Str;
extern "C" int func_00681AF0(const char* s);
extern "C" void BasicString_Reserve(Str* s, u32 n);
extern "C" Str* BasicString_ReplaceRange(Str* s, u32 pos, u32 n, const char* first, const char* last, Tag t);
struct Str {
    u32 w[3];
    Str(const char* s, Tag t) {
        u32* p = (u32*)this;
        for (u32 i = 0; i < 3; i++) p[i] = 0;
        u32 n = func_00681AF0(s);
        BasicString_Reserve(this, n);
        BasicString_ReplaceRange(this, 0, 0, s, s + n, t);
    }
};
struct Message_MsgPushCameraController : CMessageTypeSet {
    SP sp;
    Str s;
    f32 f;
    Message_MsgPushCameraController(const SP& p, f32 v, Tag t) : sp(p), s(0, t), f(v) {}
    virtual ~Message_MsgPushCameraController();
};
struct boost_detail_sp_counted_impl_p_Message_MsgPushCameraController : boost_detail_sp_counted_base {
    Message_MsgPushCameraController* px_;
    boost_detail_sp_counted_impl_p_Message_MsgPushCameraController(Message_MsgPushCameraController* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgPushCameraController();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgPushCameraController* px; boost_detail_sp_counted_base* pi; };
inline void T102Throw() { std_bad_alloc e; func_000D15C0(e); }
extern "C" void Message_MsgPushCameraController_MakeSharedPtr(R* t, const SP* a, const f32* b) {
    Tag tag;
    HeapStack_Push(2);
    Message_MsgPushCameraController* o = new Message_MsgPushCameraController(*a, *b, tag);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgPushCameraController(o);
    if (t->pi == 0) {
        delete o;
        T102Throw();
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgPushCameraController_MakeSharedPtr was func_002DF3C0 (address 0x002DF3C0); evidence: analysis/naming/names.csv */
