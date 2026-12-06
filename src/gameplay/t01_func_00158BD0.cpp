#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_001597A0(void*);
class SQFile {
public:
    virtual ~SQFile();
    void operator delete(void* p) { func_000D6BF0(p); }
};
struct D_00158BD0 { void* vt; void* p; u8 own; };
SQFile::~SQFile() {
    D_00158BD0* d = (D_00158BD0*)this;
    if (d->p) {
        if (d->own) {
            func_001597A0(d->p);
            d->p = 0;
            d->own = 0;
        }
    }
}
