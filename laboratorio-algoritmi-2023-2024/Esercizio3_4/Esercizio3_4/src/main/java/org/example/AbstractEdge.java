package org.example;

public interface AbstractEdge<V,L> {
    V getStart(); // il nodo di partenza dell'arco
    V getEnd(); // il nodo di arrivo dell'arco
    L getLabel(); // l'etichetta dell'arco
}

