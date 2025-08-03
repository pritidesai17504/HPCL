// #include <stdio.h>
// #include <omp.h>

// int main(void)
// {
//     #pragma omp parallel
//     printf("Hello, world.\n");
//     return 0;
// }

#include <stdio.h>
#include <omp.h>

int main() {
    int num_threads;

    
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    printf("\nSequential Hello World:\n");
    for (int i = 0; i < num_threads; i++) {
        printf("Hello, World from iteration %d\n", i);
    }

    printf("\nParallel Hello World:\n");

    omp_set_num_threads(num_threads);

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        printf("Hello, World from thread %d\n", tid);
    }

    return 0;
}
