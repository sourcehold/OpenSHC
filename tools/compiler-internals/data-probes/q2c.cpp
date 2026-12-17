// How the resolver's `ptr` compiles against the forms a plain variable offers.
// MODE 1: StructResolver-like template (Instance: COMDAT definition, ptr = &instance) through ::ptr->
// MODE 2: plain extern variable, (&s)->
// MODE 3: plain extern variable plus a __declspec(selectany) T* const ptr = &s, through ptr->
// MODE 4: non-template struct with static members (instance declared, ptr selectany), through ::ptr->
// MODE 5: plain extern variable, s.
struct S {
    int a;
    int b;
    int arr[16];
    void m(int);
};
#if MODE == 1
template <typename T, int A> struct Inst {
    static T instance;
    static T* const ptr;
};
template <typename T, int A> T Inst<T, A>::instance;
template <typename T, int A> T* const Inst<T, A>::ptr = &instance;
#define P (Inst<S, 2>::ptr)
#elif MODE == 2
extern S s;
#define P (&s)
#elif MODE == 3
extern S s;
extern __declspec(selectany) S* const s_ptr = &s;
#define P s_ptr
#elif MODE == 4
struct DAT_S {
    static S instance;
    static S* const ptr;
};
__declspec(selectany) S* const DAT_S::ptr = &DAT_S::instance;
#define P (DAT_S::ptr)
#elif MODE == 5
extern S s;
#define P (&s)
#endif
void ext(int);
int f2(int v)
{
    P->a = v;
    ext(v);
    return P->a + P->b;
}
int f3(int i) { return P->arr[i] + P->arr[i + 1]; }
void f4(int v)
{
    P->m(v);
    P->m(v + 1);
}
#if MODE == 5
int g2(int v)
{
    s.a = v;
    ext(v);
    return s.a + s.b;
}
#else
int g2(int v) { return f2(v); }
#endif
