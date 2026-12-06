#include "common.h"
extern "C" void* func_000D6BD0(int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CC_CShapeCollision {
    CC_CShapeCollision(int a, int b);
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int);
    char pad[0x40];
};
struct It { int a; };
extern "C" void func_001ECFB0(int, CC_CShapeCollision*);
extern "C" void List_InsertPtr(It*, char*, char**, CC_CShapeCollision**);
extern int D_00872F94;
extern int D_00872F48;
extern "C" int AddShapeCollision(char* self, int a) {
    CC_CShapeCollision* p = new CC_CShapeCollision(a, 0);
    It out;
    p->v3(D_00872F94);
    func_001ECFB0(D_00872F48, p);
    char* e = self + 0x134;
    List_InsertPtr(&out, self + 0x130, &e, &p);
    return 1;
}
/* AddShapeCollision was func_001091E0 (address 0x001091E0); evidence: analysis/naming/names.csv */
