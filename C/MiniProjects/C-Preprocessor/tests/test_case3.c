#include "config.h"
#include "math_utils.h"

#define APP_TAG "PREPROCESSOR_V1"
#define WEIGHTED_SUM(a, b, c) ((a) * 2 + (b) * 3 + (c))

int printf(const char *fmt, ...);

int main() {
    // 1. Fake directives and comments inside strings must remain untouched
    printf("Header test: #include \"config.h\" // not a comment\n");
    printf("Block test: /* BUFFER_SIZE = %d */ TAX_RATE = %d\n", BUFFER_SIZE, TAX_RATE);

    // 2. Escaped quotes inside string literals
    printf("Formula \"WEIGHTED_SUM(4, 5, 6)\" = %d\n", WEIGHTED_SUM(4, 5, 6));

    /* 3. Multi-line comment containing quotes "should be removed" */
    int score = WEIGHTED_SUM((10 + 2), 5, 9);
    printf("[%s] Final Score: %d\n", APP_TAG, score);

    return 0;
}

