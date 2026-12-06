#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void v1(); virtual void v2(); };
struct SC {
  Cnt* c;
  SC() {}
  SC(const SC& o) : c(o.c) { if (c) c->use++; }
  ~SC() { Cnt* x = c; if (x) { if (--x->use == 0) { x->v1(); if (--x->weak == 0) x->v2(); } } }
};
struct SP {
  void* p; SC sc;
  SP() {}
  SP(const SP& o) : p(o.p), sc(o.sc) {}
};
extern "C" void func_0010BD30(void*, const void*, int, int, f32, SP);
extern "C" {
SP Message_MsgFinishPathKeepRun_MakeSharedPtr();
SP Message_MsgStartPathKeepRun_MakeSharedPtr(void*, void*);
extern char D_007F7DF0[];
}
extern "C" void GimTriggerPlaneControlSonic_SendPathKeepRunMessage(char* t, int a, int flag) {
  if (flag) {
    func_0010BD30(t + 0x20, D_007F7DF0, 0x41, a, 0.0f, SP((const SP&)Message_MsgStartPathKeepRun_MakeSharedPtr(t + 0x1A8, t + 0x1AC)));
  } else {
    func_0010BD30(t + 0x20, D_007F7DF0, 0x44, a, 0.0f, SP((const SP&)Message_MsgFinishPathKeepRun_MakeSharedPtr()));
  }
}
/* GimTriggerPlaneControlSonic_SendPathKeepRunMessage was func_00419CC0 (address 0x00419CC0); evidence: analysis/naming/names.csv */
