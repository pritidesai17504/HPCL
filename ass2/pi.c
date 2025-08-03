#include <stdio.h>
#include <omp.h>

void calculate_pi(int num_threads) {
    long num_steps = 100000000;
    double step = 1.0 / (double)num_steps;
    double x, pi = 0.0;
    int i;

    omp_set_num_threads(num_threads);

    double start = omp_get_wtime();

    #pragma omp parallel for private(x) reduction(+:pi)
    for (i = 0; i < num_steps; i++) {
        x = (i + 0.5) * step;
        pi += 4.0 / (1.0 + x * x);
    }
    pi *= step;
    double end = omp_get_wtime();
    printf("Threads: %d | Pi: %.15f | Time: %f seconds\n", num_threads, pi, end - start);
}

int main() {
    calculate_pi(1); 
    calculate_pi(2); 
    calculate_pi(4); 

    return 0;
}
