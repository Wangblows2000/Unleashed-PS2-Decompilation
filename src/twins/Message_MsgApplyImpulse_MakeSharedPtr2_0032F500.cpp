#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F9760(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class CMessageTypeSet : public CMessage { public: virtual ~CMessageTypeSet() {} };
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(void* s) { func_001F9760(this, s); } };
class Message_MsgApplyImpulse : public CMessageTypeSet {
public:
    CVector m10, m20, m30;
    f32 f;
    u8 b;
    s32 c, d;
    Message_MsgApplyImpulse(void* s1, void* s2, void* s3, f32 ff, u8 bb, s32 cc, s32 dd) : m10(s1), m20(s2), m30(s3), f(ff), b(bb), c(cc), d(dd) {}
    virtual ~Message_MsgApplyImpulse() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgApplyImpulse : public boost_detail_sp_counted_base { public: Message_MsgApplyImpulse* p; boost_detail_sp_counted_impl_p_Message_MsgApplyImpulse(Message_MsgApplyImpulse* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgApplyImpulse() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgApplyImpulse* px; boost_detail_sp_counted_impl_p_Message_MsgApplyImpulse* pn; };
extern "C" void Message_MsgApplyImpulse_MakeSharedPtr2(SP* out, void* s1, void* s2, void* s3, f32* pf, u8* pb, s32* pc, s32* pd) {
    HeapStack_Push(2);
    Message_MsgApplyImpulse* p = new Message_MsgApplyImpulse(s1, s2, s3, *pf, *pb, *pc, *pd);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgApplyImpulse(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgApplyImpulse_MakeSharedPtr2 was func_0032F500 (address 0x0032F500); evidence: analysis/naming/names.csv */
