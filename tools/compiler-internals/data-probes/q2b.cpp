// Q2 edge cases. MODE 1: extern declarations; MODE 2: definitions in this TU; MODE 3: internal-linkage (static)
// definitions; MODE 4: like 1 but the array has no bound and access goes through a T* const ptr (resolver ::ptr).
struct S {
    int a;
    int b;
    double d;
};
#if MODE == 1
extern int g;
extern S s;
extern int tab[32];
extern double dd;
#elif MODE == 2
int g;
S s;
int tab[32];
double dd;
#elif MODE == 3
static int g;
static S s;
static int tab[32];
static double dd;
#elif MODE == 4
extern int g;
extern S s_;
extern int tab[];
extern double dd;
static S* const sp = &s_;
#define s (*sp)
#endif
void ext(int);
int f1(int v)
{
    g = v;
    ext(v);
    return g;
} // reload after an unknown call?
int f2()
{
    s.a = 1;
    ext(0);
    return s.a + s.b;
}
double f3(double x)
{
    dd = x * 2.0;
    ext(1);
    return dd + s.d;
}
int f4()
{
    int t = 0;
    for (int i = 0; i < 32; i++)
        t += tab[i];
    return t;
}
int f5() { return g + s.b; } // a never-written static may fold to 0
void setall(int v)
{
    g = v;
    tab[3] = v;
    s.b = v;
    dd = v;
}
