#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void vector_scalar_add(int n, float scalar, int num_threads) {
    float *a = (float *)malloc(n * sizeof(float));

    for (int i = 0; i < n; i++) {
        a[i] = i * 1.0f;
    }

    omp_set_num_threads(num_threads);

    double start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        a[i] += scalar;
    }
    double end = omp_get_wtime();
    printf("Vector Size = %d |Threads = %d|Time = %f seconds\n", n, num_threads, end - start);
    free(a);
}

int main() {
    int vector_size = 10000000;  
    float scalar = 5.0f;

    for (int t = 1; t <= 4; t *= 2) {
        vector_scalar_add(vector_size, scalar, t);
    }
    return 0;
}
