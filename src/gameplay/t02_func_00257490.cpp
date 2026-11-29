#include "common.h"
class UnkVirt_00257490 { public: char pad[0x1C]; virtual ~UnkVirt_00257490(); };
struct It257490 { UnkVirt_00257490** p; };
inline bool operator==(It257490 a, It257490 b) { return a.p == b.p; }
inline bool operator!=(It257490 a, It257490 b) { return !(a == b); }
struct V257490 { int f0; int size; UnkVirt_00257490** data; char mC[4]; };
extern "C" void func_00259F80(void*);
extern "C" void func_00257490(V257490* v) {
    It257490 e; e.p = v->data + v->size;
    It257490 i; i.p = v->data;
    for (; i != e; i.p++) {
        delete *i.p;
    }
    v->size = 0;
    func_00259F80(v->mC);
}
