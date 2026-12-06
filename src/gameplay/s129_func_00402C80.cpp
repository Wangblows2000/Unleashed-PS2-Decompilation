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
class Message_MsgHitReactionPlate : public CMessageTypeSet {
public:
    s32 b;
    char pad1[0xC];
    CVector m20, m30;
    s32 d;
    char pad2[0xC];
    Message_MsgHitReactionPlate(s32 x, void* s1, void* s2, s32 dd) : b(x), m20(s1), m30(s2), d(dd) {}
    virtual ~Message_MsgHitReactionPlate() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgHitReactionPlate : public boost_detail_sp_counted_base { public: Message_MsgHitReactionPlate* p; boost_detail_sp_counted_impl_p_Message_MsgHitReactionPlate(Message_MsgHitReactionPlate* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgHitReactionPlate() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgHitReactionPlate* px; boost_detail_sp_counted_impl_p_Message_MsgHitReactionPlate* pn; };
extern "C" void Message_MsgHitReactionPlate_MakeSharedPtr(SP* out, s32* a, void* s1, void* s2, s32* dp) {
    HeapStack_Push(2);
    Message_MsgHitReactionPlate* p = new Message_MsgHitReactionPlate(*a, s1, s2, *dp);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgHitReactionPlate(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgHitReactionPlate_MakeSharedPtr was func_00402C80 (address 0x00402C80); evidence: analysis/naming/names.csv */
