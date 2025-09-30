#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "merge_quick_sort.h"
#include "unity.h"

int compare_int(const void *a, const void *b)
{
    const int *int_a = (const int *)a;
    const int *int_b = (const int *)b;

    if (*int_a < *int_b)
    {
        return -1;
    }
    else if (*int_a > *int_b)
    {
        return 1;
    }
    else
    {
        return 0; // If values are equal
    }
}

void test_merge_sort_empty_array(void)
{
    int *a = NULL; // Uses a pointer to NULL to represent an empty array
    merge_sort((void **)&a, 0, compare_int);
    // No need to assert on empty array
}

void test_merge_sort_single_element_array(void)
{
    int value = 42;
    int *a[] = {&value};
    merge_sort((void **)a, 1, compare_int);
    assert(*a[0] == 42);
}

void test_merge_sort_sorted_array(void)
{
    int values[] = {1, 2, 3, 4, 5};
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]};
    merge_sort((void **)a, 5, compare_int);
    for (int i = 0; i < 5; i++)
    {
        assert(*a[i] == i + 1);
    }
}

void test_merge_sort_reverse_sorted_array(void)
{
    int values[] = {5, 4, 3, 2, 1};
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]};
    merge_sort((void **)a, 5, compare_int);
    for (int i = 0; i < 5; i++)
    {
        assert(*a[i] == i + 1);
    }
}

void test_quick_sort_empty_array(void)
{
    int *a = NULL; // Uses a pointer to NULL to represent an empty array
    quick_sort((void **)&a, 0, compare_int);
    // Non c'è bisogno di assert su un array vuoto
}

void test_quick_sort_single_element_array(void)
{
    int value = 42;
    int *a[] = {&value};
    quick_sort((void **)a, 1, compare_int);
    assert(*a[0] == 42);
}

void test_quick_sort_sorted_array(void)
{
    int values[] = {1, 2, 3, 4, 5};
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]};
    quick_sort((void **)a, 5, compare_int);
    for (int i = 0; i < 5; i++)
    {
        assert(*a[i] == i + 1);
    }
}

void test_quick_sort_reverse_sorted_array(void)
{
    int values[] = {5, 4, 3, 2, 1};
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]};
    quick_sort((void **)a, 5, compare_int);
    for (int i = 0; i < 5; i++)
    {
        assert(*a[i] == i + 1);
    }
}

int main(void)
{
    test_merge_sort_empty_array();
    printf("test_merge_sort_empty_array: PASSED");

    test_merge_sort_single_element_array();
    printf("\ntest_merge_sort_single_element_array: PASSED");

    test_merge_sort_sorted_array();
    printf("\ntest_merge_sort_sorted_array: PASSED");

    test_merge_sort_reverse_sorted_array();
    printf("\ntest_merge_sort_reverse_sorted_array: PASSED");

    test_quick_sort_empty_array();
    printf("\ntest_quick_sort_empty_array: PASSED");

    test_quick_sort_single_element_array();
    printf("\ntest_quick_sort_single_element_array: PASSED");

    test_quick_sort_sorted_array();
    printf("\ntest_quick_sort_sorted_array: PASSED");

    test_quick_sort_reverse_sorted_array();
    printf("\ntest_quick_sort_reverse_sorted_array: PASSED");

    printf("\n\nAll tests passed successfully!\n\n");

    return 0;
}
