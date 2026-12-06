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
class Message_MsgSpringImpulse : public CMessageTypeSet {
public:
    CVector m10, m20;
    f32 f0, f1;
    u8 b0, b1, b2;
    s32 c;
    Message_MsgSpringImpulse(void* s1, void* s2, f32 a, f32 b, u8 x, u8 y, u8 z, s32 cc) : m10(s1), m20(s2), f0(a), f1(b), b0(x), b1(y), b2(z), c(cc) {}
    virtual ~Message_MsgSpringImpulse() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgSpringImpulse : public boost_detail_sp_counted_base { public: Message_MsgSpringImpulse* p; boost_detail_sp_counted_impl_p_Message_MsgSpringImpulse(Message_MsgSpringImpulse* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgSpringImpulse() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgSpringImpulse* px; boost_detail_sp_counted_impl_p_Message_MsgSpringImpulse* pn; };
extern "C" void Message_MsgSpringImpulse_MakeSharedPtr3(SP* out, void* s1, void* s2, f32* pa, f32* pb, u8* x, u8* y, u8* z, s32* pc) {
    HeapStack_Push(2);
    Message_MsgSpringImpulse* p = new Message_MsgSpringImpulse(s1, s2, *pa, *pb, *x, *y, *z, *pc);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgSpringImpulse(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgSpringImpulse_MakeSharedPtr3 was func_0032D6D0 (address 0x0032D6D0); evidence: analysis/naming/names.csv */
