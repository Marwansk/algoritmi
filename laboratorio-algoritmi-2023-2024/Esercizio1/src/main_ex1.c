#include <assert.h> // Inclusione della libreria per le asserzioni
#include <stdio.h>  // Inclusione della libreria per la gestione dell'input/output
#include <stdlib.h> // Inclusione della libreria per la gestione della memoria dinamica
#include "merge_quick_sort.h" // Inclusione dell'header contenente le implementazioni di merge_sort e quick_sort
#include "unity.h" // Inclusione della libreria Unity per il testing

// Funzione di confronto per interi
int compare_int(const void *a, const void *b)
{
    const int *int_a = (const int *)a; // Casting del puntatore generico a puntatore a intero
    const int *int_b = (const int *)b; // Casting del puntatore generico a puntatore a intero

    if (*int_a < *int_b) // Se il primo intero è minore del secondo
    {
        return -1; // Ritorna un valore negativo
    }
    else if (*int_a > *int_b) // Se il primo intero è maggiore del secondo
    {
        return 1; // Ritorna un valore positivo
    }
    else
    {
        return 0; // Se i valori sono uguali, ritorna 0
    }
}

// Test per array vuoto con merge_sort
void test_merge_sort_empty_array(void)
{
    int *a = NULL; // Usa un puntatore a NULL per rappresentare un array vuoto
    merge_sort((void **)&a, 0, compare_int); // Chiamata alla funzione merge_sort con array vuoto
    // Nessun assert necessario su un array vuoto
}

// Test per array con un solo elemento con merge_sort
void test_merge_sort_single_element_array(void)
{
    int value = 42; // Definizione di un valore intero
    int *a[] = {&value}; // Array di puntatori a interi contenente un solo elemento
    merge_sort((void **)a, 1, compare_int); // Chiamata alla funzione merge_sort con un solo elemento
    assert(*a[0] == 42); // Verifica che il valore rimanga invariato dopo l'ordinamento
}

// Test per array già ordinato con merge_sort
void test_merge_sort_sorted_array(void)
{
    int values[] = {1, 2, 3, 4, 5}; // Definizione di un array ordinato
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]}; // Array di puntatori agli elementi dell'array
    merge_sort((void **)a, 5, compare_int); // Chiamata alla funzione merge_sort
    for (int i = 0; i < 5; i++) // Ciclo per verificare l'ordine
    {
        assert(*a[i] == i + 1); // Verifica che l'array sia ancora ordinato
    }
}

// Test per array ordinato al contrario con merge_sort
void test_merge_sort_reverse_sorted_array(void)
{
    int values[] = {5, 4, 3, 2, 1}; // Definizione di un array ordinato in modo decrescente
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]}; // Array di puntatori agli elementi dell'array
    merge_sort((void **)a, 5, compare_int); // Chiamata alla funzione merge_sort
    for (int i = 0; i < 5; i++) // Ciclo per verificare l'ordine
    {
        assert(*a[i] == i + 1); // Verifica che l'array sia stato ordinato correttamente
    }
}

// Test per array vuoto con quick_sort
void test_quick_sort_empty_array(void)
{
    int *a = NULL; // Usa un puntatore a NULL per rappresentare un array vuoto
    quick_sort((void **)&a, 0, compare_int); // Chiamata alla funzione quick_sort con array vuoto
    // Nessun assert necessario su un array vuoto
}

// Test per array con un solo elemento con quick_sort
void test_quick_sort_single_element_array(void)
{
    int value = 42; // Definizione di un valore intero
    int *a[] = {&value}; // Array di puntatori a interi contenente un solo elemento
    quick_sort((void **)a, 1, compare_int); // Chiamata alla funzione quick_sort con un solo elemento
    assert(*a[0] == 42); // Verifica che il valore rimanga invariato dopo l'ordinamento
}

// Test per array già ordinato con quick_sort
void test_quick_sort_sorted_array(void)
{
    int values[] = {1, 2, 3, 4, 5}; // Definizione di un array ordinato
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]}; // Array di puntatori agli elementi dell'array
    quick_sort((void **)a, 5, compare_int); // Chiamata alla funzione quick_sort
    for (int i = 0; i < 5; i++) // Ciclo per verificare l'ordine
    {
        assert(*a[i] == i + 1); // Verifica che l'array sia ancora ordinato
    }
}

// Test per array ordinato al contrario con quick_sort
void test_quick_sort_reverse_sorted_array(void)
{
    int values[] = {5, 4, 3, 2, 1}; // Definizione di un array ordinato in modo decrescente
    int *a[] = {&values[0], &values[1], &values[2], &values[3], &values[4]}; // Array di puntatori agli elementi dell'array
    quick_sort((void **)a, 5, compare_int); // Chiamata alla funzione quick_sort
    for (int i = 0; i < 5; i++) // Ciclo per verificare l'ordine
    {
        assert(*a[i] == i + 1); // Verifica che l'array sia stato ordinato correttamente
    }
}

int main(void)
{
    test_merge_sort_empty_array(); // Esegue il test per l'array vuoto con merge_sort
    printf("test_merge_sort_empty_array: PASSED");

    test_merge_sort_single_element_array(); // Esegue il test per un singolo elemento con merge_sort
    printf("\ntest_merge_sort_single_element_array: PASSED");

    test_merge_sort_sorted_array(); // Esegue il test per array già ordinato con merge_sort
    printf("\ntest_merge_sort_sorted_array: PASSED");

    test_merge_sort_reverse_sorted_array(); // Esegue il test per array ordinato al contrario con merge_sort
    printf("\ntest_merge_sort_reverse_sorted_array: PASSED");

    test_quick_sort_empty_array(); // Esegue il test per array vuoto con quick_sort
    printf("\ntest_quick_sort_empty_array: PASSED");

    test_quick_sort_single_element_array(); // Esegue il test per un singolo elemento con quick_sort
    printf("\ntest_quick_sort_single_element_array: PASSED");

    test_quick_sort_sorted_array(); // Esegue il test per array già ordinato con quick_sort
    printf("\ntest_quick_sort_sorted_array: PASSED");

    test_quick_sort_reverse_sorted_array(); // Esegue il test per array ordinato al contrario con quick_sort
    printf("\ntest_quick_sort_reverse_sorted_array: PASSED");

    printf("\n\nAll tests passed successfully!\n\n"); // Messaggio di successo

    return 0; // Ritorna 0 per indicare successo
}

