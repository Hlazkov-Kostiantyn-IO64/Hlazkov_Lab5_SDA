#include <stdio.h>

#define N 8

static unsigned int rng_state = 5;

static int random_in_range(int low, int high)
{
    rng_state = rng_state * 1664525u + 1013904223u;
    return low + (int)((rng_state >> 16) % (unsigned int)(high - low + 1));
}

void print_matrix(int a[N][N])
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }
}

void print_antidiagonal(int a[N][N])
{
    printf("Anti-diagonal (from bottom-left):");
    for (int k = 0; k < N; k++) {
        printf("%4d", a[N - 1 - k][k]);
    }
    printf("\n");
}

void fill_matrix(int a[N][N], int mode)
{
    rng_state = 5;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            a[i][j] = random_in_range(10, 99);
        }
    }
    for (int k = 0; k < N; k++) {
        if (mode == 1) {
            a[N - 1 - k][k] = 10 + 11 * k;
        } else if (mode == 3) {
            a[N - 1 - k][k] = 10 + 11 * (N - 1 - k);
        }
    }
}

void sort_antidiagonal(int a[N][N], int *c, int *r, int *passes)
{
    int bound = 1;
    int last = 0;
    int t = 0;

    while (bound <= N - 1) {
        last = N - 1;
        for (int j = N - 1; j >= bound; j--) {
            (*c)++;
            if (a[N - j][j - 1] > a[N - 1 - j][j]) {
                t = a[N - j][j - 1];
                a[N - j][j - 1] = a[N - 1 - j][j];
                a[N - 1 - j][j] = t;
                (*r) += 3;
                last = j;
            }
        }
        (*passes)++;
        bound = last + 1;
    }
}

int main(void)
{
    int a[N][N];
    int mode = 0;
    int c = 0;
    int r = 0;
    int passes = 0;

    printf("Initial state of the anti-diagonal\n");
    printf("(1 - sorted, 2 - random, 3 - reversed, other - exit): ");
    while (scanf("%d", &mode) == 1 && mode >= 1 && mode <= 3) {
        fill_matrix(a, mode);
        c = 0;
        r = 0;
        passes = 0;

        printf("\nBefore sorting:\n");
        print_matrix(a);
        print_antidiagonal(a);

        sort_antidiagonal(a, &c, &r, &passes);

        printf("\nAfter sorting:\n");
        print_matrix(a);
        print_antidiagonal(a);
        printf("Passes: %d, C (comparisons): %d, R (assignments): %d\n", passes, c, r);

        printf("\nInitial state of the anti-diagonal\n");
        printf("(1 - sorted, 2 - random, 3 - reversed, other - exit): ");
    }
    printf("\n");

    return 0;
}