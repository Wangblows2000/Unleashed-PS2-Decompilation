#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class CMessageTypeGet : public CMessage { public: virtual ~CMessageTypeGet() {} };
class Message_MsgGetReactionPlateActorID : public CMessageTypeGet {
public:
    s32 b, c, d;
    Message_MsgGetReactionPlateActorID(s32 x, s32 y) : b(x), c(y), d(0) {}
    virtual ~Message_MsgGetReactionPlateActorID() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateActorID : public boost_detail_sp_counted_base { public: Message_MsgGetReactionPlateActorID* p; boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateActorID(Message_MsgGetReactionPlateActorID* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateActorID() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgGetReactionPlateActorID* px; boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateActorID* pn; };
extern "C" void Message_MsgGetReactionPlateActorID_MakeSharedPtr(SP* out, s32* a, s32* b) {
    HeapStack_Push(2);
    Message_MsgGetReactionPlateActorID* p = new Message_MsgGetReactionPlateActorID(*a, *b);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgGetReactionPlateActorID(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgGetReactionPlateActorID_MakeSharedPtr was func_00402AD0 (address 0x00402AD0); evidence: analysis/naming/names.csv */
