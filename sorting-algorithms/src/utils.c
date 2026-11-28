#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

void generateRandomArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) arr[i] = rand() % 100001;
}

void copyArray(const int source[], int destination[], int n) {
    int i;
    for (i = 0; i < n; i++) destination[i] = source[i];
}

void printArray(const int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

void fillSortedArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) arr[i] = i;
}

void fillReverseArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) arr[i] = n - i;
}

void fillDuplicateArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) arr[i] = rand() % 10;
}
