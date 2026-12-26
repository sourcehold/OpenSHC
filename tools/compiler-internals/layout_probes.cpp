// Block-layout probes for layout_probe.py (msvc-backend.md, "Block layout").
// The shape of UpdateTannersWorkshop's state machine, cut down: every arm reads its own table
// (t0, t1, ...) so each body can be found in the listing. Compile and read with
//     python tools/compiler-internals/layout_probe.py tools/compiler-internals/layout_probes.cpp --flow

struct B {
    short state;
    short idx;
    short blend;
    int frame;
    short cycle;
};
extern B g_b[];
extern int g_id;
extern int g_mode;
extern signed char t0[], t1[], t2[], t6[], t7[], t9[], t10[];

#define S g_b[g_id]
#define BLENDTAIL                                                                                                      \
    if (S.idx == 0)                                                                                                    \
        S.blend = 31;                                                                                                  \
    else if (S.blend > 0)                                                                                              \
        S.blend -= 1;
#define DONECHAIN                                                                                                      \
    if (done) {                                                                                                        \
        S.idx = 0;                                                                                                     \
        if (S.state == 0)                                                                                              \
            S.state = 1;                                                                                               \
        else if (S.state == 1)                                                                                         \
            S.state = 2;                                                                                               \
        else if (S.state == 10) {                                                                                      \
            S.cycle += 1;                                                                                              \
            S.state = 0;                                                                                               \
        }                                                                                                              \
    }                                                                                                                  \
    if (S.blend > 31)                                                                                                  \
        S.blend = 31;
#define ARM0                                                                                                           \
    {                                                                                                                  \
        signed char f = t0[S.idx];                                                                                     \
        if (f <= 0)                                                                                                    \
            done = 1;                                                                                                  \
        else                                                                                                           \
            S.frame = f;                                                                                               \
        BLENDTAIL                                                                                                      \
    }
#define ARMA                                                                                                           \
    {                                                                                                                  \
        signed char f = t1[S.idx];                                                                                     \
        if (f <= 0)                                                                                                    \
            done = 1;                                                                                                  \
        else                                                                                                           \
            S.frame = f + 12;                                                                                          \
    }
#define ARMB                                                                                                           \
    {                                                                                                                  \
        signed char f = t2[S.idx];                                                                                     \
        if (f <= 0)                                                                                                    \
            done = 1;                                                                                                  \
        else                                                                                                           \
            S.frame = f;                                                                                               \
    }
#define ARM6                                                                                                           \
    {                                                                                                                  \
        signed char f = t6[S.idx];                                                                                     \
        if (f <= 0)                                                                                                    \
            goto doneWithBlend;                                                                                        \
        S.frame = f + 6;                                                                                               \
        S.blend = S.idx;                                                                                               \
    }
#define ARM7                                                                                                           \
    {                                                                                                                  \
        signed char f = t7[S.idx];                                                                                     \
        if (f <= 0)                                                                                                    \
            done = 1;                                                                                                  \
        else                                                                                                           \
            S.frame = f + 25;                                                                                          \
        BLENDTAIL                                                                                                      \
    }
#define ARM9                                                                                                           \
    {                                                                                                                  \
        signed char f = t9[S.idx];                                                                                     \
        if (f <= 0)                                                                                                    \
            done = 1;                                                                                                  \
        else                                                                                                           \
            S.frame = f + 51;                                                                                          \
        BLENDTAIL                                                                                                      \
    }
#define ARM10                                                                                                          \
    {                                                                                                                  \
        if (g_mode == 0) {                                                                                             \
            signed char f = t10[S.idx];                                                                                \
            if (f > 0) {                                                                                               \
                S.frame = f + 77;                                                                                      \
                goto blend;                                                                                            \
            }                                                                                                          \
        }                                                                                                              \
    doneWithBlend:                                                                                                     \
        done = 1;                                                                                                      \
    blend:                                                                                                             \
        S.blend = S.idx;                                                                                               \
    }

// `||` arms: t1 and t2 bodies land after the t10 arm, the join is moved up by FgCodeMotion and the
// shared blend store survives in the t9 arm (the blend tail of t10 jumps back to it).
void orArms()
{
    int done = 0;
    if (S.state == 0)
        ARM0 else if (S.state == 1 || S.state == 3 || S.state == 5) ARMA else if (S.state == 2 || S.state == 4)
            ARMB else if (S.state == 6) ARM6 else if (S.state == 7) ARM7 else if (S.state == 9)
                ARM9 else if (S.state == 10) ARM10 DONECHAIN
}

// One arm per state: the bodies stay inline, identical later arms are cross-jumped into the first
// copy (`cmp 3; je` into the state-1 body), and the t10 arm's blend store falls into the join, so
// the decrement of the t0 arm jumps forward into it.
void separateArms()
{
    int done = 0;
    if (S.state == 0)
        ARM0 else if (S.state == 1) ARMA else if (S.state == 2) ARMB else if (S.state == 3) ARMA else if (S.state == 4)
            ARMB else if (S.state == 5) ARMA else if (S.state == 6) ARM6 else if (S.state == 7)
                ARM7 else if (S.state == 9) ARM9 else if (S.state == 10) ARM10 DONECHAIN
}

// The shared tail written out in each arm: the late tail merge keeps the earliest copy (t6) and the
// t10 arm jumps back into it.
void writtenOut()
{
    int done = 0;
    if (S.state == 0)
        ARM0 else if (S.state == 1 || S.state == 3 || S.state == 5) ARMA else if (S.state == 2 || S.state == 4)
            ARMB else if (S.state == 6)
        {
            signed char f = t6[S.idx];
            if (f <= 0)
                done = 1;
            else
                S.frame = f + 6;
            S.blend = S.idx;
        }
    else if (S.state == 7)
        ARM7 else if (S.state == 9) ARM9 else if (S.state == 10)
        {
            if (g_mode == 0) {
                signed char f = t10[S.idx];
                if (f <= 0)
                    done = 1;
                else
                    S.frame = f + 77;
            } else {
                done = 1;
            }
            S.blend = S.idx;
        }
    DONECHAIN
}
