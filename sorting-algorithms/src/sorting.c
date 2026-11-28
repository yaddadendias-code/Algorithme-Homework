#include <stdio.h>
#include <stdlib.h>
#include "sorting.h"

void bubbleSort(int arr[], int n) {
    int i, j, temp, swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(int arr[], int n) {
    int i, j, minIndex, temp;
    for (i = 0; i < n - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

void insertionSort(int arr[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *leftArray = malloc((size_t)n1 * sizeof(int));
    int *rightArray = malloc((size_t)n2 * sizeof(int));
    int i, j, k;

    if (leftArray == NULL || rightArray == NULL) {
        free(leftArray);
        free(rightArray);
        printf("Memory allocation failed.\n");
        return;
    }

    for (i = 0; i < n1; i++) leftArray[i] = arr[left + i];
    for (j = 0; j < n2; j++) rightArray[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (leftArray[i] <= rightArray[j]) arr[k++] = leftArray[i++];
        else arr[k++] = rightArray[j++];
    }
    while (i < n1) arr[k++] = leftArray[i++];
    while (j < n2) arr[k++] = rightArray[j++];

    free(leftArray);
    free(rightArray);
}

void mergeSort(int arr[], int left, int right) {
    int mid;
    if (left < right) {
        mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int partition(int arr[], int low, int high) {
    int middle = low + (high - low) / 2;
    int a = arr[low], b = arr[middle], c = arr[high];
    int pivot;
    int i = low - 1;
    int j = high + 1;
    int temp;

    if ((a <= b && b <= c) || (c <= b && b <= a)) pivot = b;
    else if ((b <= a && a <= c) || (c <= a && a <= b)) pivot = a;
    else pivot = c;

    while (1) {
        do { i++; } while (arr[i] < pivot);
        do { j--; } while (arr[j] > pivot);
        if (i >= j) return j;
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void quickSort(int arr[], int low, int high) {
    int pivotIndex;
    if (low < high) {
        pivotIndex = partition(arr, low, high);
        quickSort(arr, low, pivotIndex);
        quickSort(arr, pivotIndex + 1, high);
    }
}
