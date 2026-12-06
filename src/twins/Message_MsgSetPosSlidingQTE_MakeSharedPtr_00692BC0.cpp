#include "common.h"
extern "C" {
void HeapStack_Push(int);
void HeapStack_Pop();
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CMessage { public: int a; char pad[8]; CMessage() { a = 0; } virtual ~CMessage() {} };
class CMessageTypeSet : public CMessage { public: virtual ~CMessageTypeSet() {} };
class Message_MsgSetPosSlidingQTE : public CMessageTypeSet { public: f32 b; f32 c; Message_MsgSetPosSlidingQTE(f32 v, f32 w) { b = v; c = w; } virtual ~Message_MsgSetPosSlidingQTE() {} };
class boost_detail_sp_counted_base { public: long use; long weak; boost_detail_sp_counted_base() { use = 1; weak = 1; } virtual ~boost_detail_sp_counted_base() {} };
class boost_detail_sp_counted_impl_p_Message_MsgSetPosSlidingQTE : public boost_detail_sp_counted_base { public: Message_MsgSetPosSlidingQTE* p; boost_detail_sp_counted_impl_p_Message_MsgSetPosSlidingQTE(Message_MsgSetPosSlidingQTE* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetPosSlidingQTE() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() { func_000D15C0(this); } };
struct SP { Message_MsgSetPosSlidingQTE* p; boost_detail_sp_counted_base* c; };
extern "C" void Message_MsgSetPosSlidingQTE_MakeSharedPtr(SP* s, f32* f, f32* g) {
  HeapStack_Push(2);
  Message_MsgSetPosSlidingQTE* p = new Message_MsgSetPosSlidingQTE(*f, *g);
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new boost_detail_sp_counted_impl_p_Message_MsgSetPosSlidingQTE(p);
  if (!s->c) {
    delete p;
    std_bad_alloc e;
  }
  func_000E9D30(&s->c, p, p);
}
/* Message_MsgSetPosSlidingQTE_MakeSharedPtr was func_00692BC0 (address 0x00692BC0); evidence: analysis/naming/names.csv */
