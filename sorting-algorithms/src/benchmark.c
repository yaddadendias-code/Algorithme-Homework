#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>
#include "benchmark.h"
#include "sorting.h"
#include "utils.h"

#define RUNS 5
#define BIG_SIZE 100000

typedef void (*SortFunction)(int [], int);

typedef struct {
    const char *name;
    SortFunction function;
} Algorithm;

void runMerge(int arr[], int n) { mergeSort(arr, 0, n - 1); }
void runQuick(int arr[], int n) { quickSort(arr, 0, n - 1); }

Algorithm algorithms[] = {
    {"Bubble Sort", bubbleSort},
    {"Selection Sort", selectionSort},
    {"Insertion Sort", insertionSort},
    {"Merge Sort", runMerge},
    {"Quick Sort", runQuick}
};

double getProcessPeakMemoryKB(void) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) != 0) return -1.0;
#if defined(__APPLE__)
    return (double)usage.ru_maxrss / 1024.0;
#else
    return (double)usage.ru_maxrss;
#endif
}

void measureOne(const int source[], int n, int algorithmIndex, double *averageMs, double *peakKB) {
    int run;
    int *copy = malloc((size_t)n * sizeof(int));
    double totalMs = 0.0;
    double maximumMemory = 0.0;

    if (copy == NULL) {
        *averageMs = -1.0;
        *peakKB = -1.0;
        return;
    }

    for (run = 0; run < RUNS; run++) {
        clock_t start, end;
        double used;
        copyArray(source, copy, n);
        start = clock();
        algorithms[algorithmIndex].function(copy, n);
        end = clock();
        totalMs += (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
        used = getProcessPeakMemoryKB();
        if (used > maximumMemory) maximumMemory = used;
    }

    *averageMs = totalMs / RUNS;
    *peakKB = maximumMemory;
    free(copy);
}

void compareAlgorithms(const int source[], int n, const char *inputType, const char *csvPath, int writeHeader) {
    FILE *file = fopen(csvPath, writeHeader ? "w" : "a");
    int i;
    double times[5], memories[5];
    int ranks[5];

    if (file == NULL) {
        printf("Cannot open %s. Create the results folder first.\n", csvPath);
        return;
    }

    if (writeHeader) fprintf(file, "input_type,array_size,algorithm,average_time_ms,process_peak_rss_kb,rank\n");

    for (i = 0; i < 5; i++) {
        if (n > 10000 && i < 3) {
            times[i] = -1.0;
            memories[i] = -1.0;
            ranks[i] = 0;
            printf("%-16s | skipped (quadratic algorithm)\n", algorithms[i].name);
        } else {
            measureOne(source, n, i, &times[i], &memories[i]);
            ranks[i] = 1;
        }
    }

    for (i = 0; i < 5; i++) {
        int j;
        if (times[i] < 0) continue;
        for (j = 0; j < 5; j++) {
            if (times[j] >= 0 && times[j] < times[i]) ranks[i]++;
        }
    }

    printf("\nInput: %s | Size: %d | Average of %d runs\n", inputType, n, RUNS);
    printf("%-16s | %-14s | %-12s | %s\n", "Algorithm", "Time (ms)", "Peak RSS (KB)", "Rank");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < 5; i++) {
        if (times[i] >= 0) {
            printf("%-16s | %-14.3f | %-12.3f | %d\n", algorithms[i].name, times[i], memories[i], ranks[i]);
            fprintf(file, "%s,%d,%s,%.6f,%.6f,%d\n", inputType, n, algorithms[i].name, times[i], memories[i], ranks[i]);
        }
    }
    fclose(file);
}

void runFullBenchmark(const char *csvPath) {
    int sizes[] = {1000, 5000, 10000, 50000, 100000};
    const char *types[] = {"random", "sorted", "reverse", "duplicates"};
    int s, t;
    int *arr;
    int first = 1;

    for (s = 0; s < 5; s++) {
        for (t = 0; t < 4; t++) {
            int n = sizes[s];
            arr = malloc((size_t)n * sizeof(int));
            if (arr == NULL) {
                printf("Memory allocation failed.\n");
                return;
            }
            if (t == 0) generateRandomArray(arr, n);
            else if (t == 1) fillSortedArray(arr, n);
            else if (t == 2) fillReverseArray(arr, n);
            else fillDuplicateArray(arr, n);
            compareAlgorithms(arr, n, types[t], csvPath, first);
            first = 0;
            free(arr);
        }
    }
    printf("\nResults saved in %s\n", csvPath);
}

void runBigArrayTest(const char *csvPath) {
    int *arr = malloc((size_t)BIG_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    generateRandomArray(arr, BIG_SIZE);
    compareAlgorithms(arr, BIG_SIZE, "big_random", csvPath, 1);
    free(arr);
    printf("Big-array results saved in %s\n", csvPath);
}
