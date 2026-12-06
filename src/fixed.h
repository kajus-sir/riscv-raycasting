#ifndef FIXED_H
#define FIXED_H

typedef int fix;

#define FIX_SHIFT  16
#define FIX_ONE    (1 << FIX_SHIFT)
#define TO_FIX(f)  ((fix)((f) * FIX_ONE))   // only on constants, so the float math happens at compile time
#define FIX_INT(a) ((a) >> FIX_SHIFT)

static inline fix fix_mul(fix a, fix b) {
    return (fix)(((long long)a * b) >> FIX_SHIFT);
}

#endif