package org.example;

import java.util.*;
public class Main {
    public static void main(String[] args) {
        // Test con Integer
        Comparator<Integer> integerComparator = Comparator.naturalOrder();
        PriorityQueue<Integer> integerQueue = new PriorityQueue<>(integerComparator);
        integerQueue.push(3);
        integerQueue.push(1);
        integerQueue.push(2);
        while (!integerQueue.empty()) {
            System.out.println(integerQueue.top());
            integerQueue.pop();
        }

        // Test con String
        Comparator<String> stringComparator = Comparator.naturalOrder();
        PriorityQueue<String> stringQueue = new PriorityQueue<>(stringComparator);
        stringQueue.push("ciao");
        stringQueue.push("buongiorno");
        stringQueue.push("arrivederci");
        while (!stringQueue.empty()) {
            System.out.println(stringQueue.top());
            stringQueue.pop();
        }

        // Test con Double
        Comparator<Double> doubleComparator = Comparator.naturalOrder();
        PriorityQueue<Double> doubleQueue = new PriorityQueue<>(doubleComparator);
        doubleQueue.push(1.2);
        doubleQueue.push(3.4);
        doubleQueue.push(2.3);
        while (!doubleQueue.empty()) {
            System.out.println(doubleQueue.top());
            doubleQueue.pop();
        }
    }
}
