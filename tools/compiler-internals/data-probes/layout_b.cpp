struct C {
    C();
    ~C();
    int v[3];
};
int b_uninit;
int b_init = 5;
C b_ctor;
int b_zz;
C::C() { v[0] = 1; }
C::~C() { v[0] = 0; }
int useB() { return b_uninit + b_init + b_ctor.v[0] + b_zz; }
