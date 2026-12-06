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
struct CMessageTypeGet : CMessage {
    CMessageTypeGet() {}
    virtual ~CMessageTypeGet();
};
extern "C" void func_001F9760(void*, const void*);
struct CVector {
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern CVector D_007C2DD0;
struct Message_MsgGetReactionPlateInfo : CMessageTypeGet {
    int k; int pad14[3];
    CVector v;
    int f30, f34, f38, f3C;
    Message_MsgGetReactionPlateInfo() : k(6), v(D_007C2DD0) { f30 = 0; f34 = 0; f38 = 1; f3C = 0; }
    virtual ~Message_MsgGetReactionPlateInfo();
};
struct boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateInfo : boost_detail_sp_counted_base {
    Message_MsgGetReactionPlateInfo* px_;
    boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateInfo(Message_MsgGetReactionPlateInfo* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateInfo();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { Message_MsgGetReactionPlateInfo* px; boost_detail_sp_counted_base* pi; };
extern "C" void Message_MsgGetReactionPlateInfo_MakeSharedPtr(R* t) {
    HeapStack_Push(2);
    Message_MsgGetReactionPlateInfo* o = new Message_MsgGetReactionPlateInfo();
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateInfo(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* Message_MsgGetReactionPlateInfo_MakeSharedPtr was func_00192C70 (address 0x00192C70); evidence: analysis/naming/names.csv */
