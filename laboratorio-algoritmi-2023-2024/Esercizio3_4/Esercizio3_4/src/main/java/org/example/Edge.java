package org.example;

import java.util.Objects;

public class Edge<V, L> implements AbstractEdge<V, L> {
    // Nodo di partenza dell'arco
    private final V start;
    // Nodo di arrivo dell'arco
    private final V end;
    // Etichetta/peso dell'arco
    private final L label;

    /*
     * COSA FA (in breve):
     * Costruttore dell'arco: inizializza i campi start, end e label
     * con i valori passati in ingresso.
     */
    public Edge(V start, V end, L label) {
        this.start = start;   // Salva il nodo di partenza
        this.end = end;       // Salva il nodo di arrivo
        this.label = label;   // Salva l'etichetta/peso
    }

    /*
     * COSA FA (in breve):
     * Restituisce il nodo di partenza dell'arco.
     */
    @Override
    public V getStart() {
        return start;  // Ritorna lo start
    }

    /*
     * COSA FA (in breve):
     * Restituisce il nodo di arrivo dell'arco.
     */
    @Override
    public V getEnd() {
        return end;  // Ritorna l'end
    }

    /*
     * COSA FA (in breve):
     * Restituisce l'etichetta/peso associata all'arco.
     */
    @Override
    public L getLabel() {
        return label;  // Ritorna la label
    }

    /*
     * COSA FA (in breve):
     * Confronta questo Edge con un altro oggetto per verificarne l'uguaglianza.
     * Due archi sono uguali se hanno stessi start, end e label.
     */
    @Override
    public boolean equals(Object o) {
        if (this == o) return true;  // Se è lo stesso oggetto in memoria -> true
        if (o == null || getClass() != o.getClass()) return false;  // Se è null o di classe diversa -> false
        Edge<?, ?> edge = (Edge<?, ?>) o;  // Effettua il cast a Edge con wildcard per i generics

        // Confronta start, end e label usando Objects.equals (gestisce anche i null)
        return Objects.equals(start, edge.start) &&
                Objects.equals(end, edge.end) &&
                Objects.equals(label, edge.label);
    }

    /*
     * COSA FA (in breve):
     * Calcola un codice di hash coerente con equals(),
     * basato su start, end e label. Utile per strutture come HashSet/HashMap.
     */
    @Override
    public int hashCode() {
        // Calcola l'hash a partire da start, end e label (gestisce null)
        return Objects.hash(start, end, label);
    }
}
