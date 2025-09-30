package org.example;

import java.util.Collection;

public interface AbstractQueue<E> {
    boolean empty(); // controlla se la coda è vuota -- O(1)
    boolean push(E e); // aggiunge un elemento alla coda -- O(logN)
    void pushAll(Collection<E> e);
    boolean contains(E e); // controlla se un elemento è in coda -- O(1)
    E top(); // accede all'elemento in cima alla coda -- O(1)
    void pop(); // rimuove l'elemento in cima alla coda -- O(logN)
    boolean remove(E e); // rimuove un elemento se presente in coda -- O(logN)
}
