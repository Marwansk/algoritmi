#include <stdio.h>   // Inclusione della libreria standard per l'input/output
#include <assert.h>   // Inclusione della libreria per le asserzioni
#include "edit_distance.h"   // Inclusione del file di intestazione per la funzione di distanza di edit

// Funzione di test per la distanza di edit tra due stringhe vuote
void test_edit_distance_empty_strings()
{
    const char *str1 = "";   // Inizializza la prima stringa come vuota
    const char *str2 = "";   // Inizializza la seconda stringa come vuota
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 0);   // Verifica che la distanza sia 0 (nessuna modifica tra due stringhe vuote)
}

// Funzione di test per la distanza di edit quando la prima stringa è vuota
void test_edit_distance_first_string_empty()
{
    const char *str1 = "";   // Inizializza la prima stringa come vuota
    const char *str2 = "test";   // Inizializza la seconda stringa con "test"
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 4);   // Verifica che la distanza sia 4 (inserire 4 caratteri)
}

// Funzione di test per la distanza di edit quando la seconda stringa è vuota
void test_edit_distance_second_string_empty()
{
    const char *str1 = "prova";   // Inizializza la prima stringa con "prova"
    const char *str2 = "";   // Inizializza la seconda stringa come vuota
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 5);   // Verifica che la distanza sia 5 (eliminare 5 caratteri)
}

// Funzione di test per la distanza di edit tra due stringhe uguali
void test_edit_distance_equal_strings()
{
    const char *str1 = "hello";   // Inizializza la prima stringa con "hello"
    const char *str2 = "hello";   // Inizializza la seconda stringa con "hello"
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 0);   // Verifica che la distanza sia 0 (nessuna modifica)
}

// Funzione di test per la distanza di edit con una singola inserzione
void test_edit_distance_single_insertion()
{
    const char *str1 = "cat";   // Inizializza la prima stringa con "cat"
    const char *str2 = "cart";   // Inizializza la seconda stringa con "cart"
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 1);   // Verifica che la distanza sia 1 (una sola inserzione)
}

// Funzione di test per la distanza di edit con una singola eliminazione
void test_edit_distance_single_deletion()
{
    const char *str1 = "cart";   // Inizializza la prima stringa con "cart"
    const char *str2 = "cat";   // Inizializza la seconda stringa con "cat"
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 1);   // Verifica che la distanza sia 1 (una sola eliminazione)
}

// Funzione di test per la distanza di edit con una sostituzione
void test_edit_distance_substitution()
{
    const char *str1 = "faramir";   // Inizializza la prima stringa con "faramir"
    const char *str2 = "angmar";   // Inizializza la seconda stringa con "angmar"
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 7);   // Verifica che la distanza sia 7 (necessità di sostituzioni)
}

// Funzione di test per la distanza di edit con una seconda sostituzione
void test_edit_distance_substitution2()
{
    const char *str1 = "baggings";   // Inizializza la prima stringa con "baggings"
    const char *str2 = "saruman";   // Inizializza la seconda stringa con "saruman"
    int distance = edit_distance(str1, str2);   // Calcola la distanza di edit tra le due stringhe
    assert(distance == 11);   // Verifica che la distanza sia 11 (necessità di sostituzioni)
}

/*

EDIT DISTANCE DYN

*/

// Funzione di test per la distanza di edit dinamica tra due stringhe vuote
void test_edit_distance_dyn_empty_strings()
{
    const char *str1 = "";   // Inizializza la prima stringa come vuota
    const char *str2 = "";   // Inizializza la seconda stringa come vuota
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 0);   // Verifica che la distanza sia 0 (nessuna modifica tra due stringhe vuote)
}

// Funzione di test per la distanza di edit dinamica quando la prima stringa è vuota
void test_edit_distance_dyn_first_string_empty()
{
    const char *str1 = "";   // Inizializza la prima stringa come vuota
    const char *str2 = "test";   // Inizializza la seconda stringa con "test"
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 4);   // Verifica che la distanza sia 4 (inserire 4 caratteri)
}

// Funzione di test per la distanza di edit dinamica quando la seconda stringa è vuota
void test_edit_distance_dyn_second_string_empty()
{
    const char *str1 = "prova";   // Inizializza la prima stringa con "prova"
    const char *str2 = "";   // Inizializza la seconda stringa come vuota
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 5);   // Verifica che la distanza sia 5 (eliminare 5 caratteri)
}

// Funzione di test per la distanza di edit dinamica tra due stringhe uguali
void test_edit_distance_dyn_equal_strings()
{
    const char *str1 = "hello";   // Inizializza la prima stringa con "hello"
    const char *str2 = "hello";   // Inizializza la seconda stringa con "hello"
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 0);   // Verifica che la distanza sia 0 (nessuna modifica)
}

// Funzione di test per la distanza di edit dinamica con una singola inserzione
void test_edit_distance_dyn_single_insertion()
{
    const char *str1 = "cat";   // Inizializza la prima stringa con "cat"
    const char *str2 = "cart";   // Inizializza la seconda stringa con "cart"
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 1);   // Verifica che la distanza sia 1 (una sola inserzione)
}

// Funzione di test per la distanza di edit dinamica con una singola eliminazione
void test_edit_distance_dyn_single_deletion()
{
    const char *str1 = "cart";   // Inizializza la prima stringa con "cart"
    const char *str2 = "cat";   // Inizializza la seconda stringa con "cat"
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 1);   // Verifica che la distanza sia 1 (una sola eliminazione)
}

// Funzione di test per la distanza di edit dinamica con una sostituzione
void test_edit_distance_dyn_substitution()
{
    const char *str1 = "faramir";   // Inizializza la prima stringa con "faramir"
    const char *str2 = "angmar";   // Inizializza la seconda stringa con "angmar"
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 7);   // Verifica che la distanza sia 7 (necessità di sostituzioni)
}

// Funzione di test per la distanza di edit dinamica con una seconda sostituzione
void test_edit_distance_dyn_substitution2()
{
    const char *str1 = "baggings";   // Inizializza la prima stringa con "baggings"
    const char *str2 = "saruman";   // Inizializza la seconda stringa con "saruman"
    int distance = edit_distance_dyn(str1, str2);   // Calcola la distanza di edit dinamica
    assert(distance == 11);   // Verifica che la distanza sia 11 (necessità di sostituzioni)
}

// Funzione main per eseguire i test
int main()
{
    // Esegui i test per la distanza di edit
    test_edit_distance_empty_strings();
    printf("test edit_distance_empty_strings: PASSED\n");
    test_edit_distance_first_string_empty();
    printf("test_edit_distance_first_string_empty: PASSED\n");
    test_edit_distance_second_string_empty();
    printf("test_edit_distance_second_string_empty: PASSED\n");
    test_edit_distance_equal_strings();
    printf("test edit_distance_equal_strings: PASSED\n");
    test_edit_distance_single_insertion();
    printf("test edit_distance_single_insertion: PASSED\n");
    test_edit_distance_single_deletion();
    printf("test edit_distance_single_deletion: PASSED\n");
    test_edit_distance_substitution();
    printf("test edit_distance_substitution: PASSED\n");
    test_edit_distance_substitution2();
    printf("test edit_distance_substitution2: PASSED\n");

    // Esegui i test per la distanza di edit dinamica
    test_edit_distance_dyn_empty_strings();
    printf("test edit_distance_dyn_empty_strings: PASSED\n");
    test_edit_distance_dyn_first_string_empty();
    printf("test edit_distance_dyn_first_string_empty: PASSED\n");
    test_edit_distance_dyn_second_string_empty();
    printf("test edit_distance_dyn_second_string_empty: PASSED\n");
    test_edit_distance_dyn_equal_strings();
    printf("test edit_distance_dyn_equal_strings: PASSED\n");
    test_edit_distance_dyn_single_insertion();
    printf("test edit_distance_dyn_single_insertion: PASSED\n");
    test_edit_distance_dyn_single_deletion();
    printf("test edit_distance_dyn_single_deletion: PASSED\n");
    test_edit_distance_dyn_substitution();
    printf("test edit_distance_dyn_substitution: PASSED\n");
    test_edit_distance_dyn_substitution2();
    printf("test edit_distance_dyn_substitution2: PASSED\n");

    printf("\nAll tests passed successfully!\n");   // Stampa che tutti i test sono stati superati

    return 0;   // Restituisce 0 per indicare che il programma è terminato correttamente
}

