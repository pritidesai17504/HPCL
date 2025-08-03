#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n = 1000;
    int a[n], b[n];
    int i;
    long long dot_product = 0;

    for (i = 0; i < n; i++) {
        a[i] = rand() % 10;
        b[i] = rand() % 10;
    }
    double start = omp_get_wtime();

    #pragma omp parallel for reduction(+:dot_product)
    for (i = 0; i < n; i++) {
        dot_product += a[i] * b[i];
    }

    double end = omp_get_wtime();

    printf("Dot product = %lld\n", dot_product);
    printf("Time taken: %f seconds\n", end - start);

    return 0;
}
