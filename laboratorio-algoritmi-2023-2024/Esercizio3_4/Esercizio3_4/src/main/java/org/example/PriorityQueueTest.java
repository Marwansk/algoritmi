package org.example;

import org.junit.Before;
import org.junit.Test;
import java.util.Comparator;
import static org.junit.Assert.*;

public class PriorityQueueTest {
    // Coda con priorità sui numeri interi (useremo un min-heap grazie al Comparator.naturalOrder())
    private PriorityQueue<Integer> queue;

    /*
     * COSA FA (in breve):
     * Inizializza la coda con priorità PRIMA di ogni test (@Before).
     * Usa un Comparator naturale (numeri più piccoli = priorità più alta).
     */
    @Before
    public void setUp() {
        // Crea una nuova PriorityQueue con ordinamento naturale (min-heap)
        queue = new PriorityQueue<>((Comparator<Integer>) Comparator.naturalOrder());
    }

    /*
     * COSA TESTA (in breve):
     * Subito dopo l'inizializzazione, la coda deve essere vuota.
     */
    @Test
    public void testEmpty() {
        assertTrue(queue.empty()); // Deve restituire true perché non abbiamo inserito nulla
    }

    /*
     * COSA TESTA (in breve):
     * Dopo un push(1), top() deve restituire 1 (l'elemento con priorità più alta).
     */
    @Test
    public void testPushAndTop() {
        assertTrue(queue.push(1));              // Inserisce 1 (ritorna true)
        assertEquals(Integer.valueOf(1), queue.top()); // La cima dev'essere 1
    }

    /*
     * COSA TESTA (in breve):
     * contains(x) è false se non c'è x; diventa true dopo averlo inserito.
     */
    @Test
    public void testContains() {
        assertFalse(queue.contains(1)); // Prima dell'inserimento, 1 non c'è
        queue.push(1);                  // Inserisci 1
        assertTrue(queue.contains(1));  // Ora deve risultare presente
    }

    /*
     * COSA TESTA (in breve):
     * pop() rimuove l'elemento di cima; se era l'unico, la coda torna vuota.
     */
    @Test
    public void testPop() {
        queue.push(1);      // Inserisci 1
        queue.pop();        // Rimuovi la cima
        assertTrue(queue.empty()); // Deve essere vuota
    }

    /*
     * COSA TESTA (in breve):
     * remove(x) rimuove una specifica occorrenza di x, se presente.
     * Dopo la rimozione, contains(x) dev'essere false.
     */
    @Test
    public void testRemove() {
        queue.push(1);           // Inserisci 1
        assertTrue(queue.remove(1));   // Rimuovi 1 (ritorna true)
        assertFalse(queue.contains(1)); // Non deve più essere presente
    }
}