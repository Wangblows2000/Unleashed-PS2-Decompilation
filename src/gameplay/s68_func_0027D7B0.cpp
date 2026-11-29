#include "common.h"
extern "C" void func_000D6BF0(void*);
class CD_00286430 { public: virtual ~CD_00286430(); };
class C_00850390 : public CD_00286430 { public: int pad; virtual ~C_00850390() {} };
class CD_0027D7B0 {
public:
    int pad;
    int n;
    C_00850390* arr;
    ~CD_0027D7B0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_0027D7B0::~CD_0027D7B0() {
    C_00850390* e = arr + n;
    C_00850390* b = arr;
    while (b < e) { --e; if (e) e->C_00850390::~C_00850390(); }
    n = 0;
    if (arr) func_000D6BF0(arr);
}
