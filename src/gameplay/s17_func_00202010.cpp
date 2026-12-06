#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_CShapeCollision { public: char pad[0x40]; virtual void v0() {} CC_CShapeCollision(int a, int b); };
struct X { char b[8]; };
extern "C" void func_002020E0(X*, void*);
extern "C" void func_002020B0(X*, void*);
extern "C" void func_00201F30(X*, int);
extern "C" void func_001F25A0(void*, int);
extern "C" void func_00202010(int* s3, void* s2, int a, int b) {
    CC_CShapeCollision* p = new CC_CShapeCollision(a, b);
    X x;
    func_002020E0(&x, p);
    func_002020B0(&x, s3);
    func_00201F30(&x, -1);
    func_001F25A0(s2, *s3);
}
