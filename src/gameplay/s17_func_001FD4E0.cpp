#include "common.h"
struct Pool { char p0[0x20]; int cap; char p1[0x2C - 0x24]; void* head; int n; };
extern Pool* D_00872F58;
extern "C" void func_00552630(Pool*, int, void*);
class hkpCdBodyPairCollector {
public:
    virtual ~hkpCdBodyPairCollector();
    static void operator delete(void* p) {
        if (p) {
            Pool* g = D_00872F58;
            int n = g->n;
            if (n >= g->cap) {
                func_00552630(g, 1, p);
            } else {
                g->n = n + 1;
                *(void**)p = g->head;
                g->head = p;
            }
        }
    }
};
hkpCdBodyPairCollector::~hkpCdBodyPairCollector() {}
