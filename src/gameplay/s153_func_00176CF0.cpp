#include "common.h"
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class C_0084B4B0 : public CC_00163E30 { public: virtual void v1() {} };
class C_0084BD20 : public C_0084B4B0 {
public:
  char pad[0x5C]; long x;
  C_0084BD20() : x(0) {}
  virtual void v2() {}
};
class C_0084BDB0 : public C_0084BD20 {
public:
  int y;
  virtual void v3() {}
  C_0084BDB0(int a);
};
C_0084BDB0::C_0084BDB0(int a) : y(a) {}
