#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define SIZE 1000000
#define SCALAR 5

void initialize_vector(int *vec, int size) {
    for (int i = 0; i < size; i++) {
        vec[i] = i;
    }
}

void scalar_add_static(int *vec, int *result, int size, int chunk) {
    double start = omp_get_wtime();

    #pragma omp parallel for schedule(static, chunk)
    for (int i = 0; i < size; i++) {
        result[i] = vec[i] + SCALAR;
    }

    double end = omp_get_wtime();
    printf("[STATIC | Chunk = %d] Time: %.6f sec\n", chunk, end - start);
}

void scalar_add_dynamic(int *vec, int *result, int size, int chunk) {
    double start = omp_get_wtime();

    #pragma omp parallel for schedule(dynamic, chunk)
    for (int i = 0; i < size; i++) {
        result[i] = vec[i] + SCALAR;
    }

    double end = omp_get_wtime();
    printf("[DYNAMIC | Chunk = %d] Time: %.6f sec\n", chunk, end - start);
}

void nowait() {
    #pragma omp parallel
    {
        int id = omp_get_thread_num();

        #pragma omp for nowait
        for (int i = 0; i < 5; i++) {
            printf("Thread %d processing loop 1 index %d\n", id, i);
        }
        printf("Thread %d moving to loop 2\n", id);

        #pragma omp for
        for (int i = 0; i < 5; i++) {
            printf("Thread %d processing loop 2 index %d\n", id, i);
        }
    }
}

int main() {
    int *vec = malloc(SIZE * sizeof(int));
    int *result = malloc(SIZE * sizeof(int));

    if (vec == NULL || result == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    initialize_vector(vec, SIZE);

    printf("\nSTATIC Schedule\n");
    scalar_add_static(vec, result, SIZE, 1);
    scalar_add_static(vec, result, SIZE, 5);
    scalar_add_static(vec, result, SIZE, 10);
    scalar_add_static(vec, result, SIZE, 20);

    printf("\nDYNAMIC Schedule\n");
    scalar_add_dynamic(vec, result, SIZE, 1);
    scalar_add_dynamic(vec, result, SIZE, 5);
    scalar_add_dynamic(vec, result, SIZE, 10);
    scalar_add_dynamic(vec, result, SIZE, 20);

    printf("\nNOWAIT Clause Output:\n");
    nowait();

    free(vec);
    free(result);

    return 0;
}
