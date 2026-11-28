#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sorting.h"
#include "utils.h"
#include "benchmark.h"

#define CSV_PATH "results/comparison.csv"


int main(void) {
    int choice, n;
    int *arr;
    srand(42);

    do {
        printf("\n========== SORTING ALGORITHMS ==========\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Merge Sort\n");
        printf("5. Quick Sort\n");
        printf("6. Compare all algorithms for one size\n");
        printf("7. Run full experiments (sizes and input types)\n");
        printf("8. Big array test (100000 elements)\n");
        printf("0. Exit\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n') {}
            choice = -1;
            continue;
        }

        if (choice >= 1 && choice <= 6) {
            printf("Enter array size: ");
            if (scanf("%d", &n) != 1 || n <= 0 || n > 100000) {
                printf("Invalid size. Enter a value from 1 to 100000.\n");
                while (getchar() != '\n') {}
                continue;
            }
            if (choice <= 3 && n > 10000) {
                printf("Use at most 10000 elements for Bubble, Selection and Insertion Sort.\n");
                continue;
            }
            arr = malloc((size_t)n * sizeof(int));
            if (arr == NULL) {
                printf("Memory allocation failed.\n");
                continue;
            }
            generateRandomArray(arr, n);

            if (choice == 6) {
                compareAlgorithms(arr, n, "random", CSV_PATH, 1);
                printf("Results saved in %s\n", CSV_PATH);
            } else {
                int *copy = malloc((size_t)n * sizeof(int));
                clock_t start, end;
                if (copy == NULL) {
                    free(arr);
                    printf("Memory allocation failed.\n");
                    continue;
                }
                copyArray(arr, copy, n);
                start = clock();
                if (choice == 1) bubbleSort(copy, n);
                else if (choice == 2) selectionSort(copy, n);
                else if (choice == 3) insertionSort(copy, n);
                else if (choice == 4) mergeSort(copy, 0, n - 1);
                else if (choice == 5) quickSort(copy, 0, n - 1);
                end = clock();
                printf("Execution time: %.3f ms\n", (double)(end - start) * 1000.0 / CLOCKS_PER_SEC);
                printf("Peak process memory (RSS): %.3f KB\n", getProcessPeakMemoryKB());
                if (n <= 50) printArray(copy, n);
                free(copy);
            }
            free(arr);
        } else if (choice == 7) {
            runFullBenchmark(CSV_PATH);
        } else if (choice == 8) {
            runBigArrayTest("results/big_array.csv");
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    printf("Program terminated.\n");
    return 0;
}
