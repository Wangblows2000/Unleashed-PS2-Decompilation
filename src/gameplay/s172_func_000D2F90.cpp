#include "common.h"
extern "C" void func_000D6BF0(void*);
class T { public: char pad[0x18]; virtual ~T(); };
class X172D2F90 {
public:
    T* arr[0x12];
    ~X172D2F90();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
X172D2F90::~X172D2F90() {
    unsigned i = 0;
    goto test;
body:
    if (arr[i]) {
        delete arr[i];
        arr[i] = 0;
    }
    i++;
test:
    if (i < 0x12) goto body;
}
