// Package in cui vive la classe: serve a organizzare le classi e a risolvere i nomi.
package org.example;

// Import delle classi di I/O (FileReader, BufferedReader, IOException, ecc.).
import java.io.*;
// Import delle collezioni (Collection, ArrayList, Set, HashSet, PriorityQueue, Comparator, ecc.).
import java.util.*;

// Dichiarazione della classe pubblica Prim: qui mettiamo l'algoritmo per la Minimum Spanning Forest (MSF).
public class Prim {

    // Metodo GENERICO e STATICO che calcola una Foresta Ricoprente Minima (MSF) su un grafo generico.
    // <V>  = tipo dei nodi (vertex)
    // <L>  = tipo delle etichette/pesi degli archi (label), deve essere Number e Comparable per poter ordinare i pesi
    public static <V, L extends Number & Comparable<L>> Collection<AbstractEdge<V, L>> minimumSpanningForest(AbstractGraph<V, L> graph) {

        // Collezione che conterrà gli archi della foresta ricoprente minima risultante.
        Collection<AbstractEdge<V, L>> result = new ArrayList<>();  // The result collection of edges

        // Insieme dei nodi già “visitati” / inclusi nella foresta. Serve a evitare cicli.
        Set<V> visited = new HashSet<>();  // The set of visited nodes

        // Coda di priorità di archi ordinata per etichetta/peso (dal più piccolo al più grande).
        // Nota: si assume che AbstractEdge::getLabel restituisca il peso e che non sia null.
        AbstractQueue<AbstractEdge<V, L>> queue = new PriorityQueue<>(Comparator.comparing(AbstractEdge::getLabel));  // The priority queue of edges, sorted by label

        // Ciclo su TUTTI i nodi del grafo per gestire anche grafi NON connessi (quindi foresta, non solo albero).
        for (V node : graph.getNodes()) {  // For each node in the graph

            // Se il nodo corrente non è ancora stato visitato, avviamo un “giro” di Prim da qui.
            if (!visited.contains(node)) {  // If the node has not been visited

                // Segna il nodo come visitato (diventa la radice del nuovo componente della foresta).
                visited.add(node);  // Mark the node as visited

                // Inserisce in coda tutti gli archi che partono da questo nodo iniziale.
                queue.pushAll(graph.getEdgesFrom(node));  // Add all edges from the node to the queue

                // Finché la coda non è vuota, estraiamo l’arco col peso minimo disponibile.
                while (!queue.empty()) {  // While the queue is not empty

                    // Guarda l’arco migliore (peso più basso) senza rimuoverlo.
                    AbstractEdge<V, L> edge = queue.top();  // Get the top edge from the queue

                    // Rimuovi effettivamente l’arco dalla coda.
                    queue.pop();  // Remove the top edge from the queue

                    // Estremi dell’arco: nodo sorgente e nodo destinazione.
                    V node1 = edge.getStart();  // Get the start node of the edge
                    V node2 = edge.getEnd();  // Get the end node of the edge

                    // Se ENTRAMBI i nodi dell’arco sono già visitati, aggiungere questo arco creerebbe un ciclo: saltiamo.
                    if (visited.contains(node1) && visited.contains(node2)) {  // If both nodes have been visited
                        continue;  // Skip this iteration
                    }

                    // *** ATTENZIONE LOGICA ***
                    // Qui si segnano come visitati sia node1 che node2.
                    // In un Prim “classico” si dovrebbe marcare SOLO il nodo nuovo (quello NON visitato).
                    // Questo codice funziona spesso, ma rischia di “saltare” espansioni corrette in alcuni casi.
                    // Lo lascio invariato perché hai chiesto solo i commenti, ma nota la differenza rispetto all’algoritmo standard.
                    visited.add(node1);  // Mark node1 as visited
                    visited.add(node2);  // Mark node2 as visited

                    // Aggiungiamo l’arco scelto alla soluzione (fa parte della foresta ricoprente minima).
                    result.add(edge);  // Add the edge to the result

                    // Prendiamo tutti gli archi che escono dal nodo NON ancora espanso (secondo la logica scelta).
                    // Se node1 è già visitato, prendiamo gli archi da node2, altrimenti da node1.
                    // Nota: con la doppia marcatura sopra, spesso entrambe le contains saranno vere, ma in molti casi
                    // uno dei due era non visitato prima di questo passo e la logica “tiene”.
                    Collection<AbstractEdge<V, L>> edges = visited.contains(node1) ? graph.getEdgesFrom(node2) : graph.getEdgesFrom(node1);  // Get the edges from the unvisited node

                    // Accodiamo questi archi per considerarli nei prossimi passi (si ordineranno da soli per peso nella PriorityQueue).
                    queue.pushAll(edges);  // Add the edges to the queue
                }
            }
        }

        // Restituiamo l’insieme di archi che costituisce la foresta ricoprente minima trovata.
        return result;  // Return the result
    }

    // Metodo main: legge un CSV di distanze, costruisce il grafo, esegue Prim e stampa risultati.
    public static void main(String[] args) {

        // Crea un grafo:
        //  - primo boolean (false): grafo NON diretto (undirected)
        //  - secondo boolean (true): grafo ETICHETTATO (gli archi hanno un peso/label)
        AbstractGraph<String, Float> graph = new Graph<>(false, true);

        // Percorso ASSOLUTO al file CSV che contiene gli archi (città1,città2,distanza).
        String csvFile = "C:\\Users\\khadi\\OneDrive\\Desktop\\laboratorio-algoritmi-2023-2024\\Esercizio3_4\\Esercizio3_4\\src\\main\\java\\org\\example\\italian_dist_graph.csv";

        // Variabile per leggere una riga alla volta.
        String line;

        // Separatore usato nel CSV (virgola).
        String cvsSplitBy = ",";

        // try-with-resources: apre il file e garantisce la chiusura del BufferedReader alla fine.
        try (BufferedReader br = new BufferedReader(new FileReader(csvFile))) {

            // Legge il file riga per riga finché non trova null (fine file).
            while ((line = br.readLine()) != null) {

                // Divide la riga sui separatori di colonna.
                String[] place = line.split(cvsSplitBy);

                // Estrae la colonna 0: nome del primo luogo/nodo.
                String place1 = place[0];

                // Estrae la colonna 1: nome del secondo luogo/nodo.
                String place2 = place[1];

                // Estrae la colonna 2: distanza (peso dell’arco) e la converte in Float.
                Float distance = Float.parseFloat(place[2]);

                // Inserisce i due nodi nel grafo (se già presenti, tipicamente l’implementazione evita duplicati).
                graph.addNode(place1);
                graph.addNode(place2);

                // Aggiunge l’arco (place1 -> place2) con peso distance.
                graph.addEdge(place1, place2, distance);

                // Aggiunge ANCHE l’arco inverso (place2 -> place1) con lo stesso peso.
                // *** Nota: dato che il grafo è NON diretto (false), molte implementazioni NON richiedono
                // di aggiungere entrambe le direzioni: basta un solo addEdge(place1, place2, distance).
                // Qui però lo stai facendo in modo esplicito e simmetrico.
                graph.addEdge(place2, place1, distance);
            }

            // Se succede un errore di I/O (file non trovato, permessi, ecc.), stampiamo lo stack trace.
        } catch (IOException e) {
            e.printStackTrace();
        }

        // Calcola la foresta ricoprente minima sul grafo costruito (può essere un singolo albero se il grafo è connesso).
        Collection<AbstractEdge<String, Float>> mst = Prim.minimumSpanningForest(graph);

        // Insieme per raccogliere tutti i nodi che compaiono negli archi della MSF (per contarli senza duplicati).
        Set<String> uniqueNodes = new HashSet<>();

        // Contatore del numero di archi nella MSF.
        int numEdges = 0;

        // Somma dei pesi totali della MSF (peso complessivo).
        float totalWeight = 0;

        // Iteriamo su ogni arco della MSF per stamparlo e aggiornare le statistiche.
        for (AbstractEdge<String, Float> edge : mst) {

            // Stampa a video “start - end : peso”.
            System.out.println(edge.getStart() + " - " + edge.getEnd() + " : " + edge.getLabel());

            // Aggiunge i due estremi all’insieme di nodi unici.
            uniqueNodes.add(edge.getStart());
            uniqueNodes.add(edge.getEnd());

            // Incrementa il conteggio degli archi.
            numEdges++;

            // Aggiunge il peso dell’arco al totale (getLabel è Float, si somma a totalWeight).
            totalWeight += edge.getLabel();
        }

        // Stampa il numero di nodi presenti nella MSF (quelli toccati dai suoi archi).
        System.out.println("Numero di nodi: " + uniqueNodes.size());

        // Stampa il numero di archi della MSF.
        System.out.println("Numero di archi: " + numEdges);

        // Stampa il peso totale della foresta ricoprente minima.
        System.out.println("Peso totale della foresta ricoprente: " + totalWeight);
    }
}