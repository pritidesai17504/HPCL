#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX 5000  

int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

void initialize_matrices(int size) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++) {
            A[i][j] = i + j;
            B[i][j] = i - j;
        }
}

void matrix_addition(int size, int num_threads, int repeats) {
    omp_set_num_threads(num_threads);
    double total_time = 0.0;

    for (int r = 0; r < repeats; r++) {
        double start = omp_get_wtime();

        #pragma omp parallel for collapse(2)
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                C[i][j] = A[i][j] + B[i][j];

        double end = omp_get_wtime();
        total_time += (end - start);
    }
    double avg_time = total_time / repeats;
    printf("Size: %4d | Threads: %2d | Avg Time: %.6f sec\n", size, num_threads, avg_time);
}

int main() {
    int sizes[] = { 250, 500,750,1000,2000,3000,4000};  
    int threads[] = {1, 2, 4, 8};                  
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int num_threads = sizeof(threads) / sizeof(threads[0]);
    int repeats = 5;  

    for (int i = 0; i < num_sizes; i++) {
        int size = sizes[i];
        initialize_matrices(size);

        for (int j = 0; j < num_threads; j++) {
            matrix_addition(size, threads[j], repeats);
        }
    }

    return 0;
}
