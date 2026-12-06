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
class CMessageTypeGet : public CMessage { public: virtual ~CMessageTypeGet() {} };
class Message_MsgIsBoost : public CMessageTypeGet { public: u8 b; Message_MsgIsBoost() { b = 0; } virtual ~Message_MsgIsBoost() {} };
class boost_detail_sp_counted_base { public: long use; long weak; boost_detail_sp_counted_base() { use = 1; weak = 1; } virtual ~boost_detail_sp_counted_base() {} };
class boost_detail_sp_counted_impl_p_Message_MsgIsBoost : public boost_detail_sp_counted_base { public: Message_MsgIsBoost* p; boost_detail_sp_counted_impl_p_Message_MsgIsBoost(Message_MsgIsBoost* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_Message_MsgIsBoost() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() { func_000D15C0(this); } };
struct SP { Message_MsgIsBoost* p; boost_detail_sp_counted_base* c; };
extern "C" void Message_MsgIsBoost_MakeSharedPtr(SP* s) {
  HeapStack_Push(2);
  Message_MsgIsBoost* p = new Message_MsgIsBoost;
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new boost_detail_sp_counted_impl_p_Message_MsgIsBoost(p);
  if (!s->c) {
    delete p;
    std_bad_alloc e;
  }
  func_000E9D30(&s->c, p, p);
}
/* Message_MsgIsBoost_MakeSharedPtr was func_003CDEF0 (address 0x003CDEF0); evidence: analysis/naming/names.csv */
