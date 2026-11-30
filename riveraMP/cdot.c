// Dustine Gian G. Rivera - S30D
// Dot product: C kernel vs x86-64 kernel

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <windows.h>    // QueryPerformanceCounter

#define RUNS 20

// defined in asmdot.asm
extern void asmdot(long long int n, double* A, double* B, double* sdot);

// C kernel: sdot = A[0]*B[0] + A[1]*B[1] + ... + A[n-1]*B[n-1]
void cdot(long long int n, double* A, double* B, double* sdot) {
    double sum = 0.0;
    long long int i;

    for (i = 0; i < n; i++) {
        sum += A[i] * B[i];
    }

    *sdot = sum;    // store the result in memory location sdot
}

// runs both kernels for one vector size, n = 2^power
void test(int power) {
    long long int n = 1LL << power;     // 1 shifted left = 2^power
    long long int i;
    int run;
    double* A;
    double* B;
    double sdot_c = 0.0, sdot_asm = 0.0;
    double time_c, time_asm;
    double total_c = 0.0, total_asm = 0.0;
    LARGE_INTEGER freq, start, end;

    // on the heap because the vectors are too big for the stack
    A = (double*)malloc(n * sizeof(double));
    B = (double*)malloc(n * sizeof(double));

    if (A == NULL || B == NULL) {
        printf("\nn = 2^%d: not enough memory\n", power);
        free(A);
        free(B);
        return;
    }

    // random values from 0.0 to 1.0
    for (i = 0; i < n; i++) {
        A[i] = (double)rand() / RAND_MAX;
        B[i] = (double)rand() / RAND_MAX;
    }

    QueryPerformanceFrequency(&freq);   // timer ticks per second

    // warm-up, not timed
    cdot(n, A, B, &sdot_c);
    asmdot(n, A, B, &sdot_asm);

    printf("\nn = 2^%d = %lld\n", power, n);
    printf("run       C (ms)  x86-64 (ms)\n");

    for (run = 1; run <= RUNS; run++) {
        // only the kernel call is timed
        QueryPerformanceCounter(&start);
        cdot(n, A, B, &sdot_c);
        QueryPerformanceCounter(&end);
        // ticks -> milliseconds
        time_c = (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

        QueryPerformanceCounter(&start);
        asmdot(n, A, B, &sdot_asm);
        QueryPerformanceCounter(&end);
        time_asm = (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

        printf("%3d %12.4lf %12.4lf\n", run, time_c, time_asm);
        total_c += time_c;
        total_asm += time_asm;
    }

    printf("C sdot      = %lf   average time = %lf ms\n", sdot_c, total_c / RUNS);
    printf("x86-64 sdot = %lf   average time = %lf ms\n", sdot_asm, total_asm / RUNS);

    // correctness check: C is the answer key, with a tiny tolerance for doubles
    if (fabs(sdot_c - sdot_asm) <= 1e-9 * fabs(sdot_c)) {
        printf("The x86-64 kernel output is correct\n");
    }
    else {
        printf("The x86-64 kernel output is NOT correct\n");
    }

    free(A);
    free(B);
}

int main() {
    srand((unsigned int)time(NULL));    // different random values each time

#ifdef _DEBUG
    printf("DEBUG mode, %d runs each\n", RUNS);
#else
    printf("RELEASE mode, %d runs each\n", RUNS);
#endif

    test(20);
    test(24);
    test(28);   // 2^30 needs 16 GB of RAM

    return 0;
}