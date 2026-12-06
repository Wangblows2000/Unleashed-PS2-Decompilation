#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F94C0(void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class CMessageTypeSet : public CMessage { public: virtual ~CMessageTypeSet() {} };
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector() { func_001F94C0(this); } };
extern "C" CVector func_000DB420(CVector*, void*);
class Message_MsgSetPlayerAutoWalk : public CMessageTypeSet {
public:
    CVector m10;
    Message_MsgSetPlayerAutoWalk(void* s) { func_000DB420(&m10, s); }
    virtual ~Message_MsgSetPlayerAutoWalk() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgSetPlayerAutoWalk : public boost_detail_sp_counted_base { public: Message_MsgSetPlayerAutoWalk* p; boost_detail_sp_counted_impl_p_Message_MsgSetPlayerAutoWalk(Message_MsgSetPlayerAutoWalk* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetPlayerAutoWalk() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgSetPlayerAutoWalk* px; boost_detail_sp_counted_impl_p_Message_MsgSetPlayerAutoWalk* pn; };
extern "C" void Message_MsgSetPlayerAutoWalk_MakeSharedPtr(SP* out, void* s) {
    HeapStack_Push(2);
    Message_MsgSetPlayerAutoWalk* p = new Message_MsgSetPlayerAutoWalk(s);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgSetPlayerAutoWalk(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgSetPlayerAutoWalk_MakeSharedPtr was func_00390410 (address 0x00390410); evidence: analysis/naming/names.csv */
