struct S {
    int v[4];
};
struct C {
    C();
    ~C();
    int v[3];
};
int a_uninit;
int a_zero = 0;
int a_init = 5;
static int a_static;
S a_struct;
int a_array[100];
C a_ctor;
int a_uninit2;
int const a_const = 7;
int const a_carr[3] = { 1, 2, 3 };
extern int const a_xconst = 9;
int a_init2 = 6;
C a_ctor2;
int useA()
{
    return a_uninit + a_zero + a_init + a_static + a_struct.v[1] + a_array[3] + a_ctor.v[0] + a_uninit2 + a_const
        + a_carr[1] + a_init2 + a_ctor2.v[1];
}
