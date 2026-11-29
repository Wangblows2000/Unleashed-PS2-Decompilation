#include "common.h"
extern "C" void func_000D6BF0(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S2 { C_0084A2C0 a, b, c; };
struct S1 { char pad[0x10]; C_0084A2C0 v; };
struct S3 { C_0084A2C0 m0, m1, m2; };
struct T { S3 s3; S2 s2; char pad[0x10]; S1 s1;
  ~T();
  static void operator delete(void* p) { func_000D6BF0(p); } };
T::~T() {}
