#include <stdio.h>   // Libreria standard per input/output (printf, ecc.)
#include <stdlib.h>  // Libreria per gestione memoria dinamica (malloc/free)
#include <string.h>  // Libreria per funzioni su stringhe (strlen, ecc.)
#include <limits.h>  // Libreria con costanti per i limiti (es. INT_MAX)

// =======================================================================
// ### DISTANZA DI EDITING BASE ###
// Versione ricorsiva semplice (senza memoization)
// Operazioni considerate: "match" (0 se i caratteri coincidono), "cancella" e "inserisci" (costo 1).
// NOTA: qui *non* è prevista una vera "sostituzione" con costo 1; il caso di caratteri diversi
// viene gestito come inserimento o cancellazione.
// =======================================================================

/*
 * COSA FA (in breve):
 * Restituisce il minore tra due interi.
 */
int min(int x, int y)
{
    return (x < y) ? x : y; // Se x < y ritorna x, altrimenti y
}

/*
 * COSA FA (in breve):
 * Calcola ricorsivamente la distanza di edit tra str1 e str2.
 * Casi base: se una stringa è vuota, la distanza è la lunghezza dell'altra.
 * Caso ricorsivo:
 *   - se i primi caratteri coincidono: prosegue su str1+1 e str2+1 (costo 0)
 *   - altrimenti considera:
 *       * cancellare il primo carattere di str2 (costo 1 + ricorsione)
 *       * inserire un carattere in str1 (costo 1 + ricorsione)
 * Prende il minimo tra le opzioni (qui non si usa una sostituzione esplicita).
 */
    int edit_distance(const char *str1, const char *str2)
    {
        if (strlen(str1) == 0)         // Se str1 è vuota...
            return strlen(str2);       // ...servono tante operazioni quanto la lunghezza di str2
        if (strlen(str2) == 0)         // Se str2 è vuota...
            return strlen(str1);       // ...servono tante operazioni quanto la lunghezza di str1

        int dno_op = INT_MAX;          // Costo "no operazione" (match). Parte da MAX per sicurezza.
        if (str1[0] == str2[0])        // Se i primi caratteri coincidono...
        {
            dno_op = edit_distance(str1 + 1, str2 + 1); // ...vai avanti senza costo aggiuntivo
        }
        int dcanc = 1 + edit_distance(str1,     str2 + 1); // Cancella primo char di str2 (equivale a inserire in str1 rispetto a str2)
        int dins  = 1 + edit_distance(str1 + 1, str2    ); // Inserisci in str1 (equivalente a cancellare da str1 rispetto a str2)

        return min(dno_op, min(dcanc, dins)); // Ritorna il minimo tra match (se possibile), cancella, inserisci
    }

// =======================================================================
// ### DISTANZA DI EDITING CON PROGRAMMAZIONE DINAMICA ###
// Versione top-down con memoization tramite matrice "cache" (len1+1 x len2+1)
// Stato: cache[i][j] memorizza la distanza tra i suffissi di lunghezze i e j.
// =======================================================================

/*
 * COSA FA (in breve):
 * Funzione di supporto ricorsiva con memoization.
 * Parametri:
 *   - str1, str2: puntatori all'inizio dei suffissi correnti
 *   - cache: matrice (len1+1) x (len2+1) con risultati già calcolati (o -1 se mancanti)
 *   - len1, len2: lunghezze dei suffissi correnti di str1 e str2
 * Casi base: se len1==0 → distanza = len2; se len2==0 → distanza = len1.
 * Se i primi caratteri coincidono, nessun costo e si scende a (len1-1, len2-1).
 * Altrimenti si considera min tra "cancella" e "inserisci" (qui non si usa sostituzione).
 */
int edit_distance_dyn_helper(const char *str1, const char *str2, int **cache, int len1, int len2)
{
    if (len1 == 0)                 // Se il suffisso di str1 è vuoto...
        return len2;               // ...servono len2 operazioni
    if (len2 == 0)                 // Se il suffisso di str2 è vuoto...
        return len1;               // ...servono len1 operazioni

    if (cache[len1][len2] != -1)   // Se il risultato è già stato calcolato...
        return cache[len1][len2];  // ...ritornalo subito

    if (str1[0] == str2[0])        // Se i primi caratteri coincidono...
    {
        cache[len1][len2] = edit_distance_dyn_helper(str1 + 1, str2 + 1, cache, len1 - 1, len2 - 1);
    }
    else
    {
        int dno_op = INT_MAX; // Qui non si effettua "no operation" su caratteri diversi; tenuto a INT_MAX per simmetria con la versione base
        int dcanc = 1 + edit_distance_dyn_helper(str1,     str2 + 1, cache, len1,     len2 - 1); // Cancella da str2 (o inserisci in str1)
        int dins  = 1 + edit_distance_dyn_helper(str1 + 1, str2,     cache, len1 - 1, len2    ); // Inserisci in str1 (o cancella da str1)

        cache[len1][len2] = min(dno_op, min(dcanc, dins)); // Salva il minimo tra le scelte
    }
    return cache[len1][len2];       // Ritorna il valore memorizzato
}

/*
 * COSA FA (in breve):
 * Calcola la distanza di edit tra str1 e str2 usando programmazione dinamica (memoization).
 * Alloca una matrice cache (len1+1) x (len2+1) inizializzata a -1, invoca l'helper,
 * poi libera la memoria e ritorna il risultato.
 */
int edit_distance_dyn(const char *str1, const char *str2)
{
    int len1 = strlen(str1);        // Lunghezza della prima stringa
    int len2 = strlen(str2);        // Lunghezza della seconda stringa

    // Alloca la matrice cache: (len1+1) righe e (len2+1) colonne
    int **cache = (int **)malloc((len1 + 1) * sizeof(int *));
    for (int i = 0; i <= len1; i++)
    {
        cache[i] = (int *)malloc((len2 + 1) * sizeof(int));
        for (int j = 0; j <= len2; j++)
        {
            cache[i][j] = -1;       // Inizializza a -1 (significa "non calcolato")
        }
    }

    int result = edit_distance_dyn_helper(str1, str2, cache, len1, len2); // Calcola la distanza con memoization

    // Libera tutta la memoria allocata per la cache
    for (int i = 0; i <= len1; i++)
    {
        free(cache[i]);
    }
    free(cache);

    return result;                  // Ritorna la distanza di edit calcolata
}
