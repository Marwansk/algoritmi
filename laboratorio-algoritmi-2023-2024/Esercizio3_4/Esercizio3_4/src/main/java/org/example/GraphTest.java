package org.example;

import org.junit.Test;
import static org.junit.Assert.*;

public class GraphTest {

    /*
     * COSA TESTA (in breve):
     * Verifica che il flag "directed" del grafo venga esposto correttamente da isDirected().
     */
    @Test
    public void testIsDirected() {
        Graph<String, Integer> graph = new Graph<>(true, false); // Crea grafo diretto (true), non etichettato (false)
        assertTrue(graph.isDirected());                           // Deve essere true
    }

    /*
     * COSA TESTA (in breve):
     * Verifica che il flag "labelled" del grafo venga esposto correttamente da isLabelled().
     */
    @Test
    public void testIsLabelled() {
        Graph<String, Integer> graph = new Graph<>(false, true); // Crea grafo non diretto (false), etichettato (true)
        assertTrue(graph.isLabelled());                          // Deve essere true
    }

    /*
     * COSA TESTA (in breve):
     * addNode(): ritorna true al primo inserimento, containsNode() vede il nodo,
     * e addNode() ritorna false se si tenta di reinserire lo stesso nodo.
     */
    @Test
    public void testAddNode() {
        Graph<String, Integer> graph = new Graph<>(false, false); // Grafo non diretto, non etichettato
        assertTrue(graph.addNode("A"));                           // Primo inserimento: true
        assertTrue(graph.containsNode("A"));                      // Il nodo A deve esistere
        assertFalse(graph.addNode("A"));                          // Reinserimento dello stesso nodo: false
    }

    /*
     * COSA TESTA (in breve):
     * addEdge() su grafo non etichettato con label null:
     * - crea l’arco A-B
     * - in grafo non diretto deve comparire anche B-A
     */
    @Test
    public void testAddEdge() {
        Graph<String, Integer> graph = new Graph<>(false, false); // Non diretto, non etichettato
        graph.addNode("A");
        graph.addNode("B");
        assertTrue(graph.addEdge("A", "B", null));                // Aggiunta arco A->B (label null)
        assertTrue(graph.containsEdge("A", "B"));                 // Deve esistere A->B
        assertTrue(graph.containsEdge("B", "A"));                 // In non diretto, anche B->A
    }

    /*
     * COSA TESTA (in breve):
     * containsNode() deve essere true per nodi aggiunti e false per nodi mai aggiunti.
     */
    @Test
    public void testContainsNode() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        assertTrue(graph.containsNode("A"));                      // A è presente
        assertFalse(graph.containsNode("B"));                     // B non è mai stato aggiunto
    }

    /*
     * COSA TESTA (in breve):
     * containsEdge() è true per un arco esistente e false per uno inesistente.
     */
    @Test
    public void testContainsEdge() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", null);
        assertTrue(graph.containsEdge("A", "B"));                 // Esiste A-B
        assertFalse(graph.containsEdge("A", "C"));                // A-C non esiste (C non c'è)
    }

    /*
     * COSA TESTA (in breve):
     * removeNode() rimuove un nodo presente e poi containsNode() deve tornare false.
     */
    @Test
    public void testRemoveNode() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        assertTrue(graph.removeNode("A"));                        // Rimozione dovrebbe riuscire
        assertFalse(graph.containsNode("A"));                     // A non deve più essere presente
    }

    /*
     * COSA TESTA (in breve):
     * removeEdge() rimuove un arco esistente; dopo la rimozione containsEdge() deve essere false.
     */
    @Test
    public void testRemoveEdge() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", null);
        assertTrue(graph.removeEdge("A", "B"));                   // Rimozione A-B
        assertFalse(graph.containsEdge("A", "B"));                // A-B non deve più esistere
    }

    /*
     * COSA TESTA (in breve):
     * numNodes() restituisce il numero corretto di nodi inseriti.
     */
    @Test
    public void testNumNodes() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        assertEquals(2, graph.numNodes());                        // Dovrebbero esserci 2 nodi
    }

    /*
     * COSA TESTA (in breve):
     * numEdges() su grafo non diretto conta gli archi senza doppioni (A-B = 1 arco).
     */
    @Test
    public void testNumEdges() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", null);
        assertEquals(1, graph.numEdges());                        // Un solo arco non diretto A-B
    }

    /*
     * COSA TESTA (in breve):
     * getNodes() deve contenere i nodi inseriti.
     */
    @Test
    public void testGetNodes() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        assertTrue(graph.getNodes().contains("A"));               // Deve contenere A
        assertTrue(graph.getNodes().contains("B"));               // Deve contenere B
    }

    /*
     * COSA TESTA (in breve):
     * getEdges() su grafo non diretto deve restituire la cardinalità corretta (senza duplicati).
     */
    @Test
    public void testGetEdges() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", null);
        assertEquals(1, graph.getEdges().size());                 // Un solo edge A-B complessivo
    }

    /*
     * COSA TESTA (in breve):
     * getNeighbours(a) deve includere b se esiste l’arco a->b.
     */
    @Test
    public void testGetNeighbours() {
        Graph<String, Integer> graph = new Graph<>(false, false);
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", null);
        assertTrue(graph.getNeighbours("A").contains("B"));       // B è vicino di A
    }

    /*
     * COSA TESTA (in breve):
     * getLabel(a,b) deve restituire la label corretta quando il grafo è etichettato.
     */
    @Test
    public void testGetLabel() {
        Graph<String, Integer> graph = new Graph<>(false, true);  // Grafo etichettato
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", 5);                               // Etichetta/peso 5
        assertEquals(Integer.valueOf(5), graph.getLabel("A", "B"));// Deve tornare 5
    }

    /*
     * COSA TESTA (in breve):
     * getEdgesFrom(a) restituisce gli archi uscenti da 'A'; con un solo arco A->B la size è 1.
     */
    @Test
    public void testGetEdgesFrom() {
        Graph<String, Integer> graph = new Graph<>(false, true);  // Non diretto, etichettato
        graph.addNode("A");
        graph.addNode("B");
        graph.addEdge("A", "B", 5);
        assertEquals(1, graph.getEdgesFrom("A").size());          // Un arco uscente da A
    }
}
