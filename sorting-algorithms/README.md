# Sorting Algorithms

**University:** Université Badji Mokhtar – Annaba  
**Department:** Computer Science Department  
**Module:** Algorithms and Data Structures  
**Instructor:** Dr. Sabri Ghazi  
**Student:** [Write your full name]  
**Group:** [Write your group]  
**Academic year:** 2026/2027  
**Programming language:** C (C11)

## 1. Project objective

The aim of this project is to implement five sorting algorithms, measure their execution time and memory usage, and compare their results for different array sizes and input types.

## 2. Project structure

```text
sorting-algorithms/
├── README.md
├── .gitignore
├── src/
│   ├── main.c
│   ├── sorting.c
│   ├── sorting.h
│   ├── benchmark.c
│   ├── benchmark.h
│   ├── utils.c
│   └── utils.h
├── results/
│   ├── comparison.csv
│   └── big_array.csv
└── tests/
    └── README.md
```

The source code is separated into three simple parts:
- `sorting.c`: the five sorting algorithms.
- `benchmark.c`: execution-time and memory measurements, comparison and experiments.
- `utils.c`: array generation, copying and displaying.
- `main.c`: the interactive menu.

## 3. Sorting algorithms

1. **Bubble Sort:** compares neighbouring elements and swaps them when they are in the wrong order. An early-exit flag stops the algorithm if no swap is made during a pass.
2. **Selection Sort:** searches for the smallest element in the unsorted part and puts it in its correct position.
3. **Insertion Sort:** takes each element and inserts it into the correct position in the already sorted left part.
4. **Merge Sort:** divides the array into two parts recursively, sorts each part, then merges the two sorted parts.
5. **Quick Sort:** partitions the array around a pivot and sorts the two parts recursively. The pivot is selected using the median of the first, middle and last elements (median-of-three).

## 4. Theoretical complexity

| Algorithm | Best time | Average time | Worst time | Extra space |
|---|---:|---:|---:|---:|
| Bubble Sort (early exit) | O(n) | O(n²) | O(n²) | O(1) |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) average recursion stack |

## 5. Compilation and execution

The memory measurement uses `getrusage()` from `<sys/resource.h>`. This is a POSIX function. On Windows, use the **MSYS2 MSYS** terminal (POSIX environment), not the UCRT64/MinGW terminal, because MinGW does not provide `getrusage()` on all toolchains.

In the MSYS2 MSYS terminal, install GCC if it is not already installed:

```bash
pacman -S gcc
```

Open a terminal in the project folder and compile:

```bash
gcc -std=c11 -Wall -Wextra -O2 src/main.c src/sorting.c src/benchmark.c src/utils.c -o sorting
```

Run the program:

```bash
./sorting
```

On Linux, the same compile and run commands can be used.

## 6. Program menu

| Choice | Action |
|---|---|
| 1 | Run Bubble Sort |
| 2 | Run Selection Sort |
| 3 | Run Insertion Sort |
| 4 | Run Merge Sort |
| 5 | Run Quick Sort |
| 6 | Compare all five algorithms for a chosen size |
| 7 | Run experiments for several sizes and input types |
| 8 | Test a large array of 100,000 values |
| 0 | Exit |

The menu continues until the user chooses 0. It checks invalid choices and invalid array sizes. For a single run, the user chooses the array size before sorting.

## 7. Measurement method

### Execution time

The program uses `clock()` from `<time.h>`. The measured time is converted to milliseconds:

```c
(double)(end - start) * 1000.0 / CLOCKS_PER_SEC
```

The array copy is made before the timer starts, so the measured time is for sorting and not for copying or printing. In the comparison, every algorithm receives its own copy of the same original array. Each algorithm is run five times and the average time is displayed.

### Memory

The program uses `getrusage(RUSAGE_SELF, &usage)` and reads `ru_maxrss`, which reports the maximum resident memory used by the process. The value is displayed and saved in KB as `process_peak_rss_kb`.

**Measurement note:** `ru_maxrss` is the process's peak resident memory, not a separate measurement of only one algorithm's allocations. It is a real operating-system measurement, but the peak value can be affected by earlier runs in the same program. This limitation is stated so that the result is not presented as algorithm-only memory.

## 8. Experiments and CSV files

Choose option **7** to run the experiment matrix. It tests these array sizes:

- 1,000
- 5,000
- 10,000
- 50,000
- 100,000

It tests four input types:

- random values;
- already sorted values;
- reverse-sorted values;
- values with many duplicates.

The random generator uses the fixed seed `42`. The program repeats each measurement five times and saves the results in `results/comparison.csv`.

Bubble Sort, Selection Sort and Insertion Sort are skipped for sizes above 10,000 because their time complexity is O(n²). Merge Sort and Quick Sort are still tested with 50,000 and 100,000 values.

Choose option **8** to test a large array of 100,000 random integers. The results are saved in `results/big_array.csv`. The two faster algorithms, Merge Sort and Quick Sort, are used for this large test.

The CSV files contain headers before the experiments are run. Run the program to generate real results on your computer. Do not write estimated or invented measurements in these files.

## 9. Experimental results and analysis

After running options 7 and 8, open the CSV files with Excel or LibreOffice Calc. Add your real observations here.

**Computer specifications:**
- CPU: [Write your processor model]
- RAM: [Write the installed RAM]
- Operating system: [Write your OS and version]
- Compiler: [Copy the result of `gcc --version`]

**Analysis:**

[After running the experiments, explain which algorithm was faster for each tested size and input type. Compare the results with the theoretical complexity table. Mention that the measured time depends on the computer, compiler and input data. Explain why the three O(n²) algorithms were skipped for the largest arrays.]

## 10. Main libraries

- `stdio.h`: input, output and CSV files.
- `stdlib.h`: memory allocation and random number generation.
- `time.h`: execution-time measurement with `clock()`.
- `sys/resource.h`: process memory measurement with `getrusage()`.

## 11. Submission checklist

- [ ] Write your full name and group at the top of this README.
- [ ] Compile and run the program on your computer.
- [ ] Run options 7 and 8 to generate the CSV results.
- [ ] Add your CPU, RAM, operating system and compiler version.
- [ ] Complete the experimental analysis using your real results.
- [ ] Push the source files, README and generated CSV files to a public GitHub repository.
- [ ] Check the repository in a private/incognito browser window.
- [ ] Submit the repository link on the e-learning platform.
