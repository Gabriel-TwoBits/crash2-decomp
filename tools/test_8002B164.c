/* Run with tools/test_8002B164.sh. Keep pointers one word wide, as for sp18 passed through an s32. */
#include "common.h"
#include "game.h"

#define NO_HIT ((s32)0xC4653601)
#define PRIOR 0x12345678

static const struct {
    s32 hitA, result, expected;
} cases[] = {
    {7, NO_HIT, 0},
    {1, -1, PRIOR},
    {7, 7, 7},
    {-1, 1, 1},
    {NO_HIT, -0x40000000, -0x40000000},
};

static unsigned int trial;
s32 D_8006CB64;

void func_8002A3B0(void *a, void *b, void *c, void *d, s32 n, s32 out) {
    s32 *hits = (s32 *)out;
    hits[1] = NO_HIT;
    hits[2] = cases[trial].hitA;
}

s32 func_8002A554(GoolObject *a, s32 *b, s32 *c, u8 *d) {
    return cases[trial].result;
}

s32 func_80030F58(s32 *box, s32 *out) {
    return 1;
}

void func_80029538(s32 a, s32 b, s32 c) {
}

/* Linux i386 exit, so the test needs no 32-bit C library. Return the first failing row (one-based). */
void _start(void) {
    static GoolObject obj;
    static s32 workspace[0x104C / 4];
    s32 a[3] = {0}, b[3] = {0}, limit;
    int status = 0;

    obj.state_flags = 0x40000000; /* fixed height */
    obj.vel[1] = 1; /* take the short path after selection */
    for (trial = 0; trial < sizeof(cases) / sizeof(cases[0]); trial++) {
        workspace[0x1048 / 4] = PRIOR;
        func_8002B164(&obj, a, b, workspace, &limit);
        if (workspace[0x1048 / 4] != cases[trial].expected) {
            status = trial + 1;
            break;
        }
    }
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(status));
}
