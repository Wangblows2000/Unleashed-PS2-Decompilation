#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void CVector_Construct(void*, void*);
extern "C" void func_000F98C0(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct MA { char b[0x10]; MA(void* s) { CVector_Construct(this, s); } };
struct MB { char b[0x10]; MB(void* s) { func_000F98C0(this, s); } };
class CC_CMessageTypeSet { public: char pad[0xC]; virtual ~CC_CMessageTypeSet(); CC_CMessageTypeSet(); };
class Message_MsgDamage : public CC_CMessageTypeSet {
public:
    s32 a;
    s32 b;
    char pad1[8];
    MA m20, m30, m40;
    MB m50;
    Message_MsgDamage(s32 x, s32 y, void* p, void* q, void* r) : a(x), b(y), m20(p), m30(q), m40(p), m50(r) {}
    virtual ~Message_MsgDamage() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgDamage : public boost_detail_sp_counted_base { public: Message_MsgDamage* p; boost_detail_sp_counted_impl_p_Message_MsgDamage(Message_MsgDamage* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgDamage() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgDamage* px; boost_detail_sp_counted_impl_p_Message_MsgDamage* pn; };
extern "C" void func_001CF560(SP* out, s32* a, s32* b, void* p, void* q, void* r) {
    HeapStack_Push(2);
    Message_MsgDamage* o = new Message_MsgDamage(*a, *b, p, q, r);
    HeapStack_Pop();
    out->px = o;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgDamage(o);
    if (!out->pn) {
        delete o;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, o, o);
}
