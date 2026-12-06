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
class Message_MsgIsDrift : public CMessageTypeGet { public: u8 b; Message_MsgIsDrift() { b = 0; } virtual ~Message_MsgIsDrift() {} };
class boost_detail_sp_counted_base { public: long use; long weak; boost_detail_sp_counted_base() { use = 1; weak = 1; } virtual ~boost_detail_sp_counted_base() {} };
class boost_detail_sp_counted_impl_p_Message_MsgIsDrift : public boost_detail_sp_counted_base { public: Message_MsgIsDrift* p; boost_detail_sp_counted_impl_p_Message_MsgIsDrift(Message_MsgIsDrift* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_Message_MsgIsDrift() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() { func_000D15C0(this); } };
struct SP { Message_MsgIsDrift* p; boost_detail_sp_counted_base* c; };
extern "C" void Message_MsgIsDrift_MakeSharedPtr(SP* s) {
  HeapStack_Push(2);
  Message_MsgIsDrift* p = new Message_MsgIsDrift;
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new boost_detail_sp_counted_impl_p_Message_MsgIsDrift(p);
  if (!s->c) {
    delete p;
    std_bad_alloc e;
  }
  func_000E9D30(&s->c, p, p);
}
/* Message_MsgIsDrift_MakeSharedPtr was func_003CDD70 (address 0x003CDD70); evidence: analysis/naming/names.csv */
