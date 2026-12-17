#ifndef RUNWAYQUEUE_H
#define RUNWAYQUEUE_H

#include <iostream>
#include "Flight.h"
using namespace std;

class RunwayQueue {
private:
    Flight** A;
    int length, capacity;

public:
    RunwayQueue(int cap = 1000) {
        capacity = cap;
        length = 0;
        A = new Flight * [cap];
    }

    ~RunwayQueue() {
        delete[] A;
    }

    int left(int i) {
        return 2 * i + 1;
    }

    int right(int i) {
        return 2 * i + 2;
    }

    int parent(int i) {
        return (i - 1) / 2;
    }

    void swapAt(int a, int b) {
        Flight* t = A[a];
        A[a] = A[b];
        A[b] = t;
    }

    bool isEmpty() {
        return length == 0;
    }

    bool isFull() {
        return length == capacity;
    }

    int size() {
        return length;
    }

    void heapifyDown(int i) {
        int largest = i;
        int l = left(i);
        int r = right(i);

        if (l < length && *A[l] > *A[largest]) {
            largest = l;
        }

        if (r < length && *A[r] > *A[largest]) {
            largest = r;
        }

        if (largest != i) {
            swapAt(i, largest);
            heapifyDown(largest);
        }
    }

    void heapifyUp(int i) {
        while (i > 0 && *A[i] > *A[parent(i)]) {
            swapAt(i, parent(i));
            i = parent(i);
        }
    }

    int indexOf(Flight* f) {
        for (int i = 0; i < length; i++) {
            if (A[i] == f) {
                return i;
            }
        }
        return -1;
    }

    bool insert(Flight* f) {
        if (isFull()) {
            cout << "Queue is full.\n";
            return false;
        }

        A[length] = f;
        length++;
        heapifyUp(length - 1);

        return true;
    }

    Flight* peek() {
        if (isEmpty()) {
            return NULL;
        }
        else {
            return A[0];
        }
    }

    Flight* extractMax() {
        if (isEmpty()) {
            return NULL;
        }

        Flight* top = A[0];

        A[0] = A[length - 1];
        length--;

        if (length > 0) {
            heapifyDown(0);
        }

        return top;
    }

    void update(Flight* f) {
        int i = indexOf(f);

        if (i == -1) {
            return;
        }

        heapifyUp(i);
    }

    void removeFlight(Flight* f) {
        int i = indexOf(f);

        if (i == -1) {
            return;
        }

        A[i] = A[length - 1];
        length--;

        if (i < length) {
            if (i > 0 && *A[i] > *A[parent(i)]) {
                heapifyUp(i);
            }
            else {
                heapifyDown(i);
            }
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "No flights are waiting.\n";
            return;
        }

        RunwayQueue tmp(length);

        for (int i = 0; i < length; i++) {
            tmp.A[i] = A[i];
        }

        tmp.length = length;

        int pos = 1;

        while (!tmp.isEmpty()) {
            Flight* f = tmp.extractMax();

            cout << pos++ << ". " << f->id << " "
                << f->destination << " " << f->airline
                << " " << f->status << " score:"
                << f->score << endl;
        }
    }
};

#endif