#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "merge_quick_sort.h"

// Function to merge two sorted subarrays
static void merge_arrays(void **array, size_t left, size_t mid, size_t right, int (*compare)(const void *, const void *))
{
    size_t size1 = mid - left + 1;
    size_t size2 = right - mid;
    void **leftArray = malloc(size1 * sizeof(void *));
    void **rightArray = malloc(size2 * sizeof(void *));

    if (!leftArray || !rightArray)
    {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < size1; i++)
        leftArray[i] = array[left + i];
    for (size_t j = 0; j < size2; j++)
        rightArray[j] = array[mid + 1 + j];

    size_t i = 0, j = 0, k = left;
    while (i < size1 && j < size2)
    {
        if (compare(leftArray[i], rightArray[j]) <= 0)
        {
            array[k++] = leftArray[i++];
        }
        else
        {
            array[k++] = rightArray[j++];
        }
    }

    while (i < size1)
        array[k++] = leftArray[i++];
    while (j < size2)
        array[k++] = rightArray[j++];

    free(leftArray);
    free(rightArray);
}

void merge_sort(void **array, size_t n, int (*compare)(const void *, const void *))
{
    if (n < 2)
        return;
    size_t mid = n / 2;
    merge_sort(array, mid, compare);
    merge_sort(array + mid, n - mid, compare);
    merge_arrays(array, 0, mid - 1, n - 1, compare);
}

// Function to swap two elements
static void swap_elements(void **x, void **y)
{
    void *temp = *x;
    *x = *y;
    *y = temp;
}

// Partition function for quicksort
static size_t partition_array(void **array, size_t low, size_t high, int (*compare)(const void *, const void *))
{
    void *pivot = array[high];
    size_t i = low;

    for (size_t j = low; j < high; j++)
    {
        if (compare(array[j], pivot) <= 0)
        {
            swap_elements(&array[i], &array[j]);
            i++;
        }
    }
    swap_elements(&array[i], &array[high]);
    return i;
}

void quick_sort(void **array, size_t n, int (*compare)(const void *, const void *))
{
    if (n <= 1)
        return;
    void *pivot = array[n / 2];
    size_t left = 0, right = n - 1;

    while (left <= right)
    {
        while (compare(array[left], pivot) < 0)
            left++;
        while (compare(array[right], pivot) > 0)
            right--;
        if (left <= right)
        {
            swap_elements(&array[left], &array[right]);
            left++;
            right--;
        }
    }

    if (right > 0)
        quick_sort(array, right + 1, compare);
    quick_sort(array + left, n - left, compare);
}
