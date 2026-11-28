#ifndef BENCHMARK_H
#define BENCHMARK_H

double getProcessPeakMemoryKB(void);
void compareAlgorithms(const int source[], int n, const char *inputType, const char *csvPath, int writeHeader);
void runFullBenchmark(const char *csvPath);
void runBigArrayTest(const char *csvPath);

#endif
