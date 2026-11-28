#include "common.h"
class C_0084A1E0;
class P { public: char pad[0x18]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(C_0084A1E0*); };
extern int D_00870990;
class C_0084A1E0 {
public:
  int a, b, c, d, e, f;
  C_0084A1E0(P* p, int b_, int c_);
  virtual void v0() {}
};
C_0084A1E0::C_0084A1E0(P* p, int b_, int c_) {
  a = D_00870990; b = b_; c = c_; e = 0; d = 0; f = 0;
  if (p) p->v3(this);
}
