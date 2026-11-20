// First experiment: guesses for the 12-byte function at 0059e940.
// Original: push esi / mov esi,ecx / call <function> / pop esi / ret 8
// i.e. a member function taking two ints that it ignores, calling another member.
struct A {
    int x;
    void g();
    int  h();
    void f1(int a, int b);
    int  f2(int a, int b);
    void f3(int a, int b);
};
void A::f1(int a, int b) { g(); }
int  A::f2(int a, int b) { return h(); }
void A::f3(int a, int b) { g(); x = 0; }
