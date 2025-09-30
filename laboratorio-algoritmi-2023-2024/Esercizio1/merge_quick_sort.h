#ifndef merge_quick_sort_h_itoutycuyvfyfyuuipyu
#define merge_quick_sort_h_itoutycuyvfyfyuuipyu


/**It implements the merge-sort algorithm to a given array
 * The array itself contains the pointers to the elements of the actual array to be sorted
 * It accepts as input the pointer to the base of the array (a pointer to a pointer to a void element),
 * the number of the elements of the array
 * and the pointer to the C compare function, which compares two void elements to sort them
 * since it uses the void type, this function can be called to sort different types of elements
 * It doesn't return a value. The array pointed to by `base` is sorted in place.
 */
void merge_sort(void **base, size_t nitems, int (*compar)(const void *, const void *));

/**It implements the quick-sort algorithm to a given array
 * The way it accesses the array is similar to that of the previous function
 * It accepts as input the pointer to the base of the array,
 * the number of the elements of the array
 * and the pointer to the C compare function, which compares two void elements to sort them
 * since it uses the void type, this function can be called to sort different types of elements
 * It doesn't return a value. The array pointed to by `base` is sorted in place.
*/
void quick_sort(void **base, size_t nitems, int (*compar)(const void *, const void *));


#endif
