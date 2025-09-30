#include <stdio.h>    // Stampa su stderr in caso di errore allocazione
#include <stdlib.h>   // malloc, free, exit
#include <string.h>   // (non usata direttamente qui, ma generalmente utile)
#include <stddef.h>   // size_t
#include "merge_quick_sort.h" // Header con le firme di merge_sort e quick_sort

// ======================================================================
// merge_arrays
// COSA FA (in breve):
//   Unisce due sotto-array adiacenti già ORDINATI in un unico sotto-array
//   ordinato (classico passo "merge" del Merge Sort).
// PARAMETRI:
//   - array: array di puntatori (void**) da fondere
//   - left, mid, right: indici che delimitano i due sotto-array:
//       [left .. mid]  e  [mid+1 .. right]
//   - compare: funzione di confronto (stile qsort), <=0 => sinistro prima.
// NOTE:
//   Alloca due buffer temporanei per i due sotto-array, li fonde in-place
//   dentro 'array' e poi libera i buffer.
// ======================================================================
static void merge_arrays(void **array, size_t left, size_t mid, size_t right,
                         int (*compare)(const void *, const void *))
{
    size_t size1 = mid - left + 1;                  // Numero di elementi nel primo sotto-array
    size_t size2 = right - mid;                     // Numero di elementi nel secondo sotto-array

    void **leftArray  = malloc(size1 * sizeof(void *));  // Buffer temporaneo per [left..mid]
    void **rightArray = malloc(size2 * sizeof(void *));  // Buffer temporaneo per [mid+1..right]

    if (!leftArray || !rightArray) {                // Controllo allocazioni
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);                         // Esce se non c'è memoria
    }

    for (size_t i = 0; i < size1; i++)              // Copia il primo sotto-array nel buffer sinistro
        leftArray[i] = array[left + i];

    for (size_t j = 0; j < size2; j++)              // Copia il secondo sotto-array nel buffer destro
        rightArray[j] = array[mid + 1 + j];

    size_t i = 0, j = 0, k = left;                  // i: indice su leftArray, j: su rightArray, k: posizione di scrittura in array

    // Finché entrambi i buffer hanno elementi, prendi il "minore" (secondo compare)
    while (i < size1 && j < size2) {
        if (compare(leftArray[i], rightArray[j]) <= 0) { // Se left[i] <= right[j]...
            array[k++] = leftArray[i++];                 // ...metti left[i] e avanza i,k
        } else {
            array[k++] = rightArray[j++];                // Altrimenti metti right[j] e avanza j,k
        }
    }

    // Copia gli eventuali resti (uno dei due buffer potrebbe avanzare)
    while (i < size1)
        array[k++] = leftArray[i++];

    while (j < size2)
        array[k++] = rightArray[j++];

    free(leftArray);                                    // Libera buffer temporanei
    free(rightArray);
}

// ======================================================================
// merge_sort
// COSA FA (in breve):
//   Ordina un array di puntatori (void**) con l'algoritmo Merge Sort.
//   Divide ricorsivamente l'array in due metà, ordina le metà e poi le unisce.
// PARAMETRI:
//   - array: array di puntatori da ordinare
//   - n: numero di elementi in 'array'
//   - compare: funzione di confronto (stile qsort)
// NOTE:
//   Chiamata a merge_arrays con indici relativi [0..n-1] sulla porzione passata.
// ======================================================================
void merge_sort(void **array, size_t n, int (*compare)(const void *, const void *))
{
    if (n < 2)                                      // Se ha 0 o 1 elemento è già ordinato
        return;

    size_t mid = n / 2;                             // Punto medio

    merge_sort(array,       mid,     compare);      // Ordina la prima metà: [0 .. mid-1]
    merge_sort(array + mid, n - mid, compare);      // Ordina la seconda metà: [mid .. n-1] (passata come porzione)

    // Unisci le due metà ordinate nella porzione corrente [0 .. n-1]
    // Nota: nella porzione attuale, il primo sotto-array è [0..mid-1], il secondo [mid..n-1]
    merge_arrays(array, 0, mid - 1, n - 1, compare);
}

// ======================================================================
// swap_elements
// COSA FA (in breve):
//   Scambia due elementi (puntatori) nell'array.
// PARAMETRI:
//   - x, y: indirizzi dei due elementi da scambiare (void**)
// ======================================================================
static void swap_elements(void **x, void **y)
{
    void *temp = *x;           // Salva *x
    *x = *y;                   // Metti *y in *x
    *y = temp;                 // Metti temp (vecchio *x) in *y
}

// ======================================================================
// partition_array
// COSA FA (in breve):
//   Partiziona la porzione di array [low..high] attorno a un pivot (qui array[high]).
//   Tutti gli elementi <= pivot finiscono a sinistra della posizione restituita.
// PARAMETRI:
//   - array: array di puntatori
//   - low, high: estremi della porzione da partizionare
//   - compare: funzione di confronto
// RITORNA:
//   - indice finale del pivot dopo la partizione
// ======================================================================
static size_t partition_array(void **array, size_t low, size_t high,
                              int (*compare)(const void *, const void *))
{
    void *pivot = array[high];            // Sceglie il pivot come ultimo elemento
    size_t i = low;                       // 'i' indica la prossima posizione "libera" nel blocco <= pivot

    for (size_t j = low; j < high; j++) { // Scorri tutti gli elementi tranne il pivot
        if (compare(array[j], pivot) <= 0) {     // Se array[j] <= pivot...
            swap_elements(&array[i], &array[j]); // ...porta array[j] nel blocco di sinistra
            i++;                                 // Avanza il confine del blocco
        }
    }
    swap_elements(&array[i], &array[high]);      // Metti il pivot al suo posto definitivo
    return i;                                    // Ritorna la posizione del pivot
}

// ======================================================================
// quick_sort
// COSA FA (in breve):
//   Ordina un array di puntatori (void**) con l'algoritmo Quick Sort (versione in-place).
//   Sceglie come pivot l'elemento centrale della porzione, partiziona e poi ricorre
//   sulle due parti.
// PARAMETRI:
//   - array: array di puntatori da ordinare
//   - n: numero di elementi in 'array'
//   - compare: funzione di confronto (stile qsort)
// NOTE:
//   Implementa la variante "Hoare-like" con due indici left/right che si muovono
//   verso il centro usando il pivot centrale.
// ======================================================================
//È un puntatore a funzione che prende due puntatori generici costanti (const void *) e restituisce un int
void quick_sort(void **array, size_t n, int (*compare)(const void *, const void *))
{
    if (n <= 1)                               // 0 o 1 elemento: già ordinato
        return;
 //pivot punta al indirizzo del elemento centrale, void lo usiamo perchè dobbiamo ritornare i generici
    void  *pivot = array[n / 2];              // Pivot scelto al centro
    size_t left = 0, right = n - 1;           // Due indici che
                                              // si avvicinano verso il centro

    // Partizione "a due indici" con pivot fisso (centrale)
    while (left <= right) {
        while (compare(array[left],  pivot) < 0) left++;  // Sposta left finché trovi elemento >= pivot
        while (compare(array[right], pivot) > 0) right--; // Sposta right finché trovi elemento <= pivot

        if (left <= right) {                                // Se i due indici non si sono incrociati...
            swap_elements(&array[left], &array[right]);     // ...scambia gli elementi fuori posto
            left++;                                         // Avanza entrambi
            right--;
        }
    }

    // Ora 'right' è l'ultimo indice della parte sinistra, 'left' è il primo della parte destra
    if (right > 0)                                          // Ricorri a sinistra se c'è almeno 1 elemento
        quick_sort(array, right + 1, compare);              // Porzione sinistra: [0 .. right]
    quick_sort(array + left, n - left, compare);            // Porzione destra:   [left .. n-1]
}
