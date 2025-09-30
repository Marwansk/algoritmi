package org.example;

import java.util.*;

public class Graph<V, L> implements AbstractGraph<V, L> {
    // true = grafo diretto (gli archi hanno verso), false = non diretto
    private final boolean directed;
    // true = archi etichettati (hanno un valore L), false = non etichettati
    private final boolean labelled;
    // Lista di adiacenza: per ogni nodo V, mappa i vicini (V) alla label (L)
    private final Map<V, Map<V, L>> nodes;

    /*
     * COSA FA (in breve):
     * Costruttore del grafo. Imposta se è diretto e/o etichettato
     * e inizializza la struttura di adiacenza vuota.
     */
    public Graph(boolean directed, boolean labelled) {
        this.directed = directed;                 // Salva se il grafo è diretto
        this.labelled = labelled;                 // Salva se il grafo è etichettato
        this.nodes = new HashMap<>();             // Inizializza la mappa dei nodi (lista di adiacenza)
    }

    /*
     * COSA FA (in breve):
     * Dice se il grafo è diretto.
     */
    @Override
    public boolean isDirected() {
        return directed;                          // Restituisce true se diretto
    }

    /*
     * COSA FA (in breve):
     * Dice se il grafo è etichettato (gli archi hanno label L).
     */
    @Override
    public boolean isLabelled() {
        return labelled;                          // Restituisce true se etichettato
    }

    /*
     * COSA FA (in breve):
     * Aggiunge il nodo 'a' se non esiste già.
     * Ritorna true se lo inserisce, false se era già presente.
     */
    @Override
    public boolean addNode(V a) {
        if (nodes.containsKey(a)) {               // Se 'a' esiste già...
            return false;                         // ...non lo reinserisce
        }
        nodes.put(a, new HashMap<>());            // Crea la sua rubrica di vicini vuota
        return true;                              // Inserimento effettuato
    }

    /*
     * COSA FA (in breve):
     * Aggiunge un arco da 'a' a 'b' con label 'l'.
     * - Se il grafo NON è etichettato ma 'l' non è null -> eccezione.
     * - Se uno dei nodi non esiste -> eccezione.
     * - Se il grafo è non diretto, aggiunge anche l'arco inverso 'b'->'a'.
     * Ritorna true (qui non distingue tra nuovo/aggiornato).
     */
    @Override
    public boolean addEdge(V a, V b, L l) {
        if (!labelled && l != null) {             // Se grafo non etichettato ma label presente...
            throw new IllegalArgumentException("Unlabelled graph cannot have labelled edges");
        }
        if (!nodes.containsKey(a) || !nodes.containsKey(b)) { // Se 'a' o 'b' non esistono...
            throw new IllegalArgumentException("Both nodes must be in the graph");
        }
        nodes.get(a).put(b, l);                   // Inserisce/aggiorna l'arco a->b con label l
        if (!directed) {                          // Se non diretto...
            nodes.get(b).put(a, l);               // ...inserisce/aggiorna anche b->a
        }
        return true;                               // Operazione conclusa
    }

    /*
     * COSA FA (in breve):
     * Dice se il nodo 'a' è presente nel grafo.
     */
    @Override
    public boolean containsNode(V a) {
        return nodes.containsKey(a);              // true se 'a' è una chiave della mappa
    }

    /*
     * COSA FA (in breve):
     * Dice se esiste l'arco da 'a' a 'b'.
     * (Per i non diretti, tipicamente esiste anche b->a.)
     */
    @Override
    public boolean containsEdge(V a, V b) {
        return nodes.containsKey(a) && nodes.get(a).containsKey(b);// true se tra i vicini di 'a' c'è 'b'
    }

    /*
     * COSA FA (in breve):
     * Rimuove il nodo 'a' e tutti gli archi che lo coinvolgono.
     * Ritorna true se 'a' esisteva ed è stato rimosso, altrimenti false.
     */
    @Override
    public boolean removeNode(V a) {
        if (!nodes.containsKey(a)) {              // Se 'a' non esiste...
            return false;                         // ...non c'è nulla da rimuovere
        }
        nodes.remove(a);                          // Rimuove la rubrica di vicini di 'a' (togliendo gli archi uscenti)
        for (Map<V, L> edges : nodes.values()) {  // Per ogni altro nodo...
            edges.remove(a);                      // ...rimuovi eventuali archi entranti verso 'a'
        }
        return true;                              // Nodo rimosso
    }

    /*
     * COSA FA (in breve):
     * Rimuove l'arco da 'a' a 'b'.
     * Se non esiste, ritorna false.
     * Se il grafo è non diretto, rimuove anche 'b'->'a'.
     */
    @Override
    public boolean removeEdge(V a, V b) {
        if (!containsEdge(a, b)) {                // Se l'arco a->b non esiste...
            return false;                         // ...niente da fare
        }
        nodes.get(a).remove(b);                   // Rimuove a->b
        if (!directed) {                          // Se non diretto...
            nodes.get(b).remove(a);               // ...rimuove anche b->a
        }
        return true;                              // Arco rimosso
    }

    /*
     * COSA FA (in breve):
     * Restituisce il numero di nodi presenti.
     */
    @Override
    public int numNodes() {
        return nodes.size();                      // Quante chiavi ci sono nella mappa 'nodes'
    }

    /*
     * COSA FA (in breve):
     * Restituisce il numero di archi presenti.
     * Nei grafi non diretti ogni collegamento è memorizzato due volte (a->b e b->a):
     * per questo si divide per 2.
     */
    @Override
    public int numEdges() {
        int count = 0;
        for (Map<V, L> edges : nodes.values()) {  // Per ogni rubrica dei vicini...
            count += edges.size();                // ...somma quanti vicini ha (archi uscenti)
        }
        return directed ? count : count / 2;      // Se non diretto, ogni arco è contato due volte
    }

    /*
     * COSA FA (in breve):
     * Restituisce l'insieme dei nodi del grafo.
     */
    @Override
    public Collection<V> getNodes() {
        return nodes.keySet(); // Le chiavi della mappa sono i nodi
    }

    /*
     * COSA FA (in breve):
     * Restituisce TUTTI gli archi del grafo come oggetti Edge(a,b,label).
     * - Se diretto: li aggiunge tutti.
     * - Se non diretto: evita i duplicati sfruttando identityHashCode per ordinare la coppia.
     */
    @Override
    public Collection<AbstractEdge<V, L>> getEdges() {
        Set<AbstractEdge<V, L>> edges = new HashSet<>(); // Set per evitare duplicati
        for (V a : nodes.keySet()) {              // Per ogni nodo 'a'...
            for (V b : nodes.get(a).keySet()) {  // ...per ogni vicino 'b' di 'a'...
                AbstractEdge<V, L> edge = new Edge<>(a, b, nodes.get(a).get(b)); // Crea l'arco a->b
                // Nei non diretti si vuole una sola rappresentazione per la coppia {a,b}
                // Si usa identityHashCode(a) <= identityHashCode(b) per decidere un ordine stabile
                if (directed || System.identityHashCode(a) <= System.identityHashCode(b)) {
                    edges.add(edge);              // Caso diretto, o ordine "a prima di b": aggiungi a->b
                } else {
                    // Caso non diretto con ordine "b prima di a": aggiungi b->a per rappresentare la stessa coppia
                    edges.add(new Edge<>(b, a, nodes.get(b).get(a)));
                }
            }
        }
        return edges;                             // Tutti gli archi (senza doppioni nei non diretti)
    }

    /*
     * COSA FA (in breve):
     * Restituisce l'insieme dei vicini del nodo 'a' (i nodi 'b' tali che esiste a->b).
     * Se 'a' non esiste, lancia eccezione.
     */
    @Override
    public Collection<V> getNeighbours(V a) {
        if (!nodes.containsKey(a)) {              // Se 'a' non è nel grafo...
            throw new IllegalArgumentException("Node must be in the graph");
        }
        return nodes.get(a).keySet();             // I vicini sono le chiavi della mappa interna di 'a'
    }

    /*
     * COSA FA (in breve):
     * Restituisce la label dell'arco a->b.
     * Se l'arco non esiste, lancia eccezione.
     */
    @Override
    public L getLabel(V a, V b) {
        if (!containsEdge(a, b)) {                // Se a->b non esiste...
            throw new IllegalArgumentException("Edge must be in the graph");
        }
        return nodes.get(a).get(b);               // Label associata a (a,b)
    }

    /*
     * COSA FA (in breve):
     * Restituisce tutti gli archi uscenti dal nodo 'node' sotto forma di oggetti Edge(node, neighbour, label).
     * (È un helper: usa getNeighbours e getLabel.)
     */
    public Collection<AbstractEdge<V, L>> getEdgesFrom(V node) {
        Collection<AbstractEdge<V, L>> edges = new ArrayList<>();
        for (V neighbour : this.getNeighbours(node)) {          // Per ogni vicino di 'node'...
            edges.add(new Edge<>(node, neighbour,               // ...crea Edge(node->neighbour,label)
                    this.getLabel(node, neighbour)));
        }
        return edges;                                           // Ritorna la lista di archi uscenti
    }
}
