#include "common.h"
class V { public: char pad[0x28]; virtual ~V(); };
struct S { char p[0x1C]; V* o; };
extern "C" void func_001ED1F0(S*, V*);
extern "C" void func_001ED040(S* s) {
    func_001ED1F0(s, s->o);
    if (s->o) {
        delete s->o;
        s->o = 0;
    }
}
