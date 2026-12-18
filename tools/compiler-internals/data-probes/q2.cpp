struct S {
    int a;
    int b;
    int arr[16];
    short h;
};
struct C {
    C();
    int x;
    int y;
};
#if MODE == 1 // plain extern declarations
extern int g;
extern S s;
extern int tab[];
extern int const k;
extern C c;
extern int const ctab[4];
#define G g
#define SS s
#define TAB tab
#define CC c
#elif MODE == 2 // plain definitions in this TU
int g;
S s;
int tab[32];
extern int const k = 7;
C c;
extern int const ctab[4] = { 1, 2, 3, 4 };
#define G g
#define SS s
#define TAB tab
#define CC c
#elif MODE == 3 // StructResolver::Instance (flag true): template static, defined (COMDAT) in every TU
template <typename T, int A> struct Inst {
    static T instance;
    static T* const ptr;
};
template <typename T, int A> T Inst<T, A>::instance;
template <typename T, int A> T* const Inst<T, A>::ptr = &instance;
extern int const k = 7;
extern int const ctab[4] = { 1, 2, 3, 4 };
typedef int I32[32];
#define G (Inst<int, 1>::instance)
#define SS (Inst<S, 2>::instance)
#define TAB (Inst<I32, 3>::instance)
#define CC (Inst<C, 4>::instance)
#elif MODE == 4 // StructResolver::Extern (flag false): template static, declared only
template <typename T, int A> struct Ext {
    static T instance;
    static T* const ptr;
};
template <typename T, int A> T* const Ext<T, A>::ptr = &instance;
extern int const k;
extern int const ctab[4];
typedef int I32[32];
#define G (Ext<int, 1>::instance)
#define SS (Ext<S, 2>::instance)
#define TAB (Ext<I32, 3>::instance)
#define CC (Ext<C, 4>::instance)
#endif
void ext(int);
static void leaf(int v)
{
    if (v > 3)
        ext(v);
}
int f1(int n)
{
    int t = 0;
    for (int i = 0; i < n; i++)
        t += TAB[i] * SS.arr[i & 15];
    return t + G;
}
int f2(int v)
{
    SS.a = v;
    leaf(v);
    return SS.a + SS.b + G;
}
int f3()
{
    G = 1;
    ext(2);
    return G + k + ctab[2];
}
void f4()
{
    for (int i = 0; i < 32; i++)
        TAB[i] = 0;
    SS.h = 0;
    SS.a = SS.b;
}
int f5(int v)
{
    CC.x = v;
    leaf(v);
    return CC.x + CC.y;
}
int f6(int i) { return ctab[i & 3] + k; }
