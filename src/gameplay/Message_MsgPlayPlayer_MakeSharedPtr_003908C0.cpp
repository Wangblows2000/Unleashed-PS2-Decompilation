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
struct Message_MsgPlayPlayer : CMessageTypeSet {
    int x; f32 y; int z;
    Message_MsgPlayPlayer(int p, f32 q, int r) { x = p; y = q; z = r; }
    virtual ~Message_MsgPlayPlayer();
};
struct boost_detail_sp_counted_impl_p_Message_MsgPlayPlayer : boost_detail_sp_counted_base {
    Message_MsgPlayPlayer* px_;
    boost_detail_sp_counted_impl_p_Message_MsgPlayPlayer(Message_MsgPlayPlayer* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgPlayPlayer();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgPlayPlayer* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgPlayPlayer_MakeSharedPtr(R* t, const int* a, const f32* b, int c) {
    HeapStack_Push(2);
    Message_MsgPlayPlayer* o = new Message_MsgPlayPlayer(*a, *b, c);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgPlayPlayer(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgPlayPlayer_MakeSharedPtr was func_003908C0 (address 0x003908C0); evidence: analysis/naming/names.csv */
