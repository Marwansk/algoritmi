package org.example;

import java.util.*;

public class PriorityQueue<E> implements AbstractQueue<E> {

    // Array che rappresenta l'heap binario (min-heap o max-heap a seconda del comparator)
    private E[] heap;
    // Comparatore usato per stabilire la priorità tra due elementi E
    private final Comparator<E> comparator;
    // Numero di elementi effettivamente presenti nell'heap (usa gli indici 0..size-1)
    private int size;

    /*
     * COSA FA (in breve):
     * Costruisce una coda con priorità vuota, usando il comparator passato.
     * Inizializza l'array interno (heap) con capacità 10 e size = 0.
     */
    public PriorityQueue(Comparator<E> comparator) {
        this.comparator = comparator;            // Salva il comparatore da usare per i confronti
        this.heap = (E[]) new Object[10];        // Crea l'array dell'heap con capacità iniziale 10
        this.size = 0;                           // All'inizio non ci sono elementi
    }

    /*
     * COSA FA (in breve):
     * Restituisce true se l'heap è vuoto (size == 0), altrimenti false.
     */

    public boolean empty() {
        return size == 0;                        // True se non ci sono elementi, false altrimenti
    }

    /*
     * COSA FA (in breve):
     * Inserisce un elemento e nell'heap.
     * Se l'array è pieno, lo ridimensiona (raddoppia).
     * Inserisce in coda e poi "risale" (sift-up) finché la proprietà di heap è rispettata.
     * Ritorna sempre true.
     */
    public boolean push(E e) {
        if (size == heap.length) {               // Se l'array è pieno...
            resize(heap.length * 2);             // ...raddoppia la capacità
        }

        heap[size] = e;                          // Metti l'elemento in fondo (alla posizione size)

        int current = size++;                    // current diventa l'indice dove abbiamo messo e; poi incrementa size
        // Finché non sei in cima (current > 0) e il genitore è "peggiore" del figlio secondo il comparator...
        while (current > 0 && comparator.compare(heap[parent(current)], heap[current]) > 0) {
            swap(current, parent(current));      // ...scambia figlio con genitore per farlo risalire
            current = parent(current);           // Aggiorna current alla posizione del genitore e ripeti
        }

        return true;                             // Inserimento avvenuto
    }

    /*
     * COSA FA (in breve):
     * Inserisce tutti gli elementi di una collection nell'heap,
     * chiamando push(e) per ciascun elemento.
     */
    public void pushAll(Collection<E> collection) {
        for (E e : collection) {                 // Per ogni elemento nella collection...
            push(e);                             // ...inseriscilo nella coda con priorità
        }
    }

    /*
     * COSA FA (in breve):
     * Restituisce true se nell'array heap esiste un elemento uguale a e (Objects.equals),
     * altrimenti false. ATTENZIONE: scorre l'intera capacità dell'array (heap.length),
     * quindi considera anche gli slot oltre size (che possono essere null).
     */
    public boolean contains(E e) {
        for (E item : heap) {                    // Scorre ogni cella dell'array (anche oltre size)
            if (Objects.equals(item, e)) {       // Confronto null-safe: true se item ed e sono "uguali"
                return true;                     // Appena trova, restituisce true
            }
        }

        return false;                            // Non trovato: restituisce false
    }

    /*
     * COSA FA (in breve):
     * Ritorna l'elemento in cima all'heap (radice), cioè quello con priorità più alta,
     * senza rimuoverlo. Se l'heap è vuoto, ritorna null.
     */
    public E top() {
        if (size == 0) {                         // Se non ci sono elementi...
            return null;                         // ...non c'è nulla da leggere
        }

        return heap[0];                          // La radice (indice 0) è sempre l'elemento di priorità massima/minima
    }

    /*
     * COSA FA (in breve):
     * Rimuove l'elemento in cima (radice).
     * Sposta l'ultimo elemento in cima, decrementa size,
     * poi fa "scendere" (heapify/sift-down) per ripristinare la proprietà di heap.
     * Se l'array è troppo "vuoto" rispetto alla capacità, lo dimezza (shrink).
     */
    public void pop() {
        if (size == 0) {                         // Se è vuoto...
            return;                              // ...non fare nulla
        }

        heap[0] = heap[--size];                  // Porta l'ultimo elemento in cima e decrementa size
        // (lo slot in fondo ora è fuori dall'intervallo valido)

        heapify(0);                              // Ripristina la proprietà di heap facendo scendere dalla radice

        if (size > 1 && size < heap.length / 4) { // Se size è meno di un quarto della capacità (e > 1)...
            resize(heap.length / 2);             // ...dimezza la capacità per risparmiare memoria
        }
    }

    /*
     * COSA FA (in breve):
     * Rimuove UNA occorrenza dell'elemento e, se presente.
     * Cerca l'indice con findIndex(e); se trovato, chiama removeAt(index) e ritorna true.
     * Altrimenti ritorna false.
     */
    public boolean remove(E e) {
        int index = findIndex(e);                // Cerca l'indice in cui si trova e (o -1 se non c'è)
        if (index != -1) {                       // Se trovato...
            removeAt(index);                     // ...rimuovi in quella posizione (e sistema l'heap)
            return true;                         // Rimozione riuscita
        }

        return false;                            // Non trovato: rimozione fallita
    }

    /*
     * COSA FA (in breve):
     * Ridimensiona la capacità dell'array interno "heap" a newSize,
     * creando un nuovo array e copiando i primi "size" elementi dal vecchio.
     */
    private void resize(int newSize) {
        E[] newHeap = (E[]) new Object[newSize]; // Crea nuovo array di capacità newSize (cast necessario con generics)
        System.arraycopy(heap, 0, newHeap, 0, size); // Copia gli elementi validi (0..size-1) nel nuovo array
        heap = newHeap;                          // Sostituisce l'array interno con quello nuovo
    }

    /*
     * COSA FA (in breve):
     * Rimuove l'elemento all'indice "index".
     * - Se è l'ultimo, lo mette a null e decrementa size.
     * - Altrimenti porta l'ultimo elemento in "index", decrementa size
     *   e poi chiama heapify(index) per ripristinare l'ordine.
     * Se l'array è molto più grande di size, lo riduce a metà.
     */
    private void removeAt(int index) {
        if (size == 0) {                         // Se l'heap è vuoto...
            return;                              // ...non fare nulla
        }

        if (index == size - 1) {                 // Se stai rimuovendo l'ULTIMO elemento...
            heap[index] = null;                  // ...svuota lo slot
            size--;                              // ...e riduci size
            return;                              // Fine: non serve sistemare nulla
        }

        heap[index] = heap[--size];              // Caso generale: sposta l'ultimo elemento nella posizione "index"
        // e riduci size (l'ultimo slot ora è fuori dall'intervallo valido)

        heapify(index);                          // Ripristina la proprietà di heap facendo "scendere" da index
        if (size > 1 && size <= heap.length / 4) { // Se size è <= un quarto della capacità (e > 1)...
            resize(heap.length / 2);             // ...dimezza la capacità
        }
    }

    /*
     * COSA FA (in breve):
     * Cerca la PRIMA occorrenza di e all'interno dei primi "size" elementi dell'heap.
     * Ritorna l'indice se trovato, altrimenti -1.
     */
    private int findIndex(E e) {
        for (int i = 0; i < size; i++) {         // Scorri solo gli elementi realmente presenti (0..size-1)
            if (Objects.equals(heap[i], e)) {    // Confronto null-safe (true anche per entrambi null)
                return i;                        // Trovato: ritorna l'indice
            }
        }

        return -1;                               // Non trovato: ritorna -1
    }

    /*
     * COSA FA (in breve):
     * Scambia gli elementi nelle posizioni i e j dell'array heap.
     */
    private void swap(int i, int j) {
        E temp = heap[i];                        // Salva l'elemento in i
        heap[i] = heap[j];                       // Metti l'elemento di j in i
        heap[j] = temp;                          // Rimetti l'elemento salvato (temp) in j
    }

    /*
     * COSA FA (in breve):
     * Calcola e ritorna l'indice del GENITORE di childIndex nell'heap 0-based.
     * Formula standard: (i - 1) / 2.
     */
    private int parent(int childIndex) {
        return (childIndex - 1) / 2;             // Indice del genitore (valido solo per childIndex > 0)
    }

    /*
     * COSA FA (in breve):
     * Calcola e ritorna l'indice del FIGLIO SINISTRO di parentIndex nell'heap 0-based.
     * Formula standard: 2*i + 1.
     */
    private int leftChild(int parentIndex) {
        return 2 * parentIndex + 1;              // Indice del figlio sinistro
    }

    /*
     * COSA FA (in breve):
     * Calcola e ritorna l'indice del FIGLIO DESTRO di parentIndex nell'heap 0-based.
     * Formula standard: 2*i + 2.
     */
    private int rightChild(int parentIndex) {
        return 2 * parentIndex + 2;              // Indice del figlio destro
    }

    /*
     * COSA FA (in breve):
     * Ripristina la proprietà di heap "facendo scendere" (sift-down) l'elemento alla posizione index.
     * Confronta il nodo con i figli e scambia col più "piccolo/migliore" finché l'ordine è corretto.
     */

    private void heapify(int index) {
        int smallestIndex = index;         // Supponi inizialmente che il più "piccolo/migliore" sia il padre

        int leftChildIndex = leftChild(index);   // Calcola indice del figlio sinistro
        // Se il sinistro esiste (indice entro size) e ha priorità migliore (compare < 0) dell'attuale "smallest"...
        if (leftChildIndex < size && comparator.compare(heap[leftChildIndex], heap[smallestIndex]) < 0) {
            smallestIndex = leftChildIndex;      // ...allora il sinistro diventa il candidato migliore
        }

        int rightChildIndex = rightChild(index); // Calcola indice del figlio destro
        // Se il destro esiste e batte l'attuale "smallest" (compare < 0)...
        if (rightChildIndex < size && comparator.compare(heap[rightChildIndex], heap[smallestIndex]) < 0) {
            smallestIndex = rightChildIndex;     // ...il destro diventa il candidato migliore
        }

        if (smallestIndex != index) {            // Se uno dei figli è migliore del padre...
            swap(index, smallestIndex);          // ...scambia padre <-> figlio migliore
            heapify(smallestIndex);              // ...e continua a sistemare ricorsivamente dalla nuova posizione
        }
    }
}
