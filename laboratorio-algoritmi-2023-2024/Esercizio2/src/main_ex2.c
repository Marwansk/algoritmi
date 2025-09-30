#include <stdio.h>  // Include la libreria per la gestione di input e output
#include <stdlib.h> // Include la libreria per la gestione della memoria dinamica
#include <string.h> // Include la libreria per la manipolazione delle stringhe
#include <time.h>   // Include la libreria per la gestione del tempo
#include "edit_distance.h" // Include il file che contiene la funzione edit_distance

#define MAX_LENGTH 500    // Definisce la lunghezza massima di una parola
#define MAX_WORDS 1000000 // Definisce il numero massimo di parole nel dizionario
#define MAX_SUGGESTIONS 5 // Numero massimo di suggerimenti di parole

// Definizione di colori per il terminale (per rendere l'output più visibile)
#define RED_BOLD "\033[1;31m"
#define GREEN_BOLD "\033[1;32m"
#define BLU_BOLD "\033[1;34m"
#define BOLD "\033[1m"
#define RESET "\033[0m"

// Funzione per rimuovere la punteggiatura da una parola
void remove_punctuation(char *str)
{
    int i = 0, j = 0;
    char punctuation[] = " .,;:!?'\""; // Array che contiene i caratteri di punteggiatura da rimuovere

    while (str[i])  // Scorre ogni carattere della stringa
    {
        int is_punctuation = 0;
        for (int k = 0; punctuation[k]; k++) // Controlla se il carattere è punteggiatura
        {
            if (str[i] == punctuation[k])
            {
                is_punctuation = 1;  // Se è punteggiatura, segna che deve essere rimossa
                str[j++] = ' ';      // Sostituisce il carattere con uno spazio
                break;
            }
        }
        if (!is_punctuation) // Se il carattere non è punteggiatura, lo mantiene
        {
            str[j++] = str[i];
        }
        i++;  // Passa al carattere successivo
    }
    str[j] = '\0';  // Aggiunge il terminatore di stringa alla fine
}

// Funzione per trovare la parola più simile nel dizionario
void closest_word(const char *word, char *dictionary[], int dict_size)
{
    char *closest_words[MAX_SUGGESTIONS] = {NULL}; // Array che memorizza le parole più simili
    int min_distances[MAX_SUGGESTIONS] = {MAX_LENGTH}; // Array che memorizza le distanze minime

    // Ciclo per confrontare la parola data con tutte le parole nel dizionario
    for (int i = 0; i < dict_size; i++)
    {
        int distance = edit_distance_dyn(word, dictionary[i]); // Calcola la distanza di modifica
                                                               // int distance = edit_distance(word, dictionary[i]); // versione base
        // Controlla se la distanza è la minima tra i suggerimenti
        for (int k = 0; k < MAX_SUGGESTIONS; k++)
        {
            if (closest_words[k] == NULL || distance < min_distances[k]) // Se il suggerimento è migliore
            {
                for (int l = MAX_SUGGESTIONS - 1; l > k; l--)  // Sposta gli altri suggerimenti
                {
                    closest_words[l] = closest_words[l - 1];
                    min_distances[l] = min_distances[l - 1];
                }
                // Aggiunge il nuovo suggerimento
                closest_words[k] = dictionary[i];
                min_distances[k] = distance;
                break;
            }
        }
    }

    // Stampa la parola e i suggerimenti
    printf("--------------------------------------------------\n");
    printf("PAROLA" BOLD " --> " RESET RED_BOLD "%s\n" RESET, word);
    for (int i = 0; i < MAX_SUGGESTIONS; i++)
    {
        if (closest_words[i] != NULL) // Se esiste un suggerimento
        {
            // Stampa il suggerimento e la sua distanza
            printf("suggerimento %d:" GREEN_BOLD "%s" RESET
                   "(Distanza di modifica = " BLU_BOLD "%d" RESET ")\n",
                   i + 1, closest_words[i], min_distances[i]);
        }
    }
}

// Funzione principale
int main(int argc, char *argv[])
{
    // Verifica che il numero di argomenti sia corretto
    if (argc != 3)
    {
        fprintf(stderr, "utilizzo: %s <dizionario> <frase da correggere>\n", argv[0]);
        return EXIT_FAILURE;  // Esce con errore se il numero di argomenti non è corretto
    }

    char *dictionary_path = argv[1]; // Percorso del file dizionario
    char *correctme_path = argv[2];  // Percorso del file da correggere
    FILE *dict_file = fopen(dictionary_path, "r"); // Apre il file dizionario
    FILE *correctme_file = fopen(correctme_path, "r"); // Apre il file da correggere

    // Verifica che il file del dizionario sia stato aperto correttamente
    if (!dict_file)
    {
        fprintf(stderr, "errore nell'apertura del dizionario\n");
        return 1;  // Esce con errore se il file del dizionario non può essere aperto
    }
    // Verifica che il file da correggere sia stato aperto correttamente
    if (correctme_file == NULL)
    {
        fprintf(stderr, "errore nell'apertura del correctme\n");
        return 1;  // Esce con errore se il file da correggere non può essere aperto
    }

    char *dictionary[MAX_WORDS]; // Array per memorizzare le parole del dizionario
    int dict_size = 0; // Numero di parole nel dizionario

    char w[MAX_LENGTH];  // Buffer per leggere una parola dal dizionario
    while (fgets(w, MAX_LENGTH, dict_file) != NULL && dict_size < MAX_WORDS) // Legge ogni parola dal dizionario
    {
        // Rimuove il carattere di nuova linea se presente
        if (w[strlen(w) - 1] == '\n')
        {
            w[strlen(w) - 1] = '\0';
        }
        dictionary[dict_size] = strdup(w); // Aggiunge la parola al dizionario
        dict_size++; // Incrementa la dimensione del dizionario
    }

    // Misura il tempo di esecuzione
    clock_t start_time = clock();
    while (fgets(w, MAX_LENGTH, correctme_file) != NULL) // Legge ogni riga del file da correggere
    {
        // Rimuove il carattere di nuova linea se presente
        if (w[strlen(w) - 1] == '\n')
        {
            w[strlen(w) - 1] = '\0';
        }

        remove_punctuation(w); // Rimuove la punteggiatura dalla riga

        // Ottiene la parola successiva dalla riga
        char *token = strtok(w, " ");
        while (token != NULL)
        {
            closest_word(token, dictionary, dict_size); // Trova i suggerimenti per la parola
            token = strtok(NULL, " "); // Passa alla parola successiva
        }
    }
    clock_t end_time = clock();
    double total_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC; // Calcola il tempo di esecuzione
    printf("tempo di esecuzione: %.4f secondi\n", total_time); // Stampa il tempo di esecuzione

    fclose(correctme_file); // Chiude il file da correggere
    fclose(dict_file); // Chiude il file dizionario

    // Libera la memoria del dizionario
    for (int i = 0; i < dict_size; i++)
    {
        free(dictionary[i]);
    }

    return EXIT_SUCCESS; // Esce con successo
}

