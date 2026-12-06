#include "common.h"
extern "C" void func_000D6BF0(void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct S2 { CVector a, b, c; };
struct S1 { char pad[0x10]; CVector v; };
struct S3 { CVector m0, m1, m2; };
struct T { S3 s3; S2 s2; char pad[0x10]; S1 s1;
  ~T();
  static void operator delete(void* p) { func_000D6BF0(p); } };
T::~T() {}
