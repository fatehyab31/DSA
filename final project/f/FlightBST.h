#ifndef FLIGHTBST_H
#define FLIGHTBST_H

#include <iostream>
#include <fstream>
#include "Flight.h"

using namespace std;

struct BNode {
    Flight* data;
    BNode* left;
    BNode* right;

    BNode(Flight* f) {
        data = f;
        left = NULL;
        right = NULL;
    }
};

class FlightBST {
private:
    BNode* root;

public:

    FlightBST() {
        root = NULL;
    }

    // Find minimum node
    BNode* findMin(BNode* r) {
        BNode* p = r;

        while (p->left != NULL) {
            p = p->left;
        }

        return p;
    }

    // Iterative insertion
    void insert(Flight* f) {
        BNode* newNode = new BNode(f);

        BNode* p = NULL;
        BNode* r = root;

        while (r != NULL) {
            p = r;

            if (newNode->data->id < r->data->id) {
                r = r->left;
            }
            else {
                r = r->right;
            }
        }

        if (p == NULL) {
            root = newNode;
        }
        else if (newNode->data->id < p->data->id) {
            p->left = newNode;
        }
        else {
            p->right = newNode;
        }
    }

    // Delete node using minimum from right subtree
    BNode* deleteNode(BNode* r, int id, Flight*& removed) {
        Flight* dummy = NULL;

        if (r == NULL) {
            return NULL;
        }

        if (id < r->data->id) {
            r->left = deleteNode(r->left, id, removed);
        }
        else if (id > r->data->id) {
            r->right = deleteNode(r->right, id, removed);
        }
        else {
            removed = r->data;

            if (r->left == NULL) {
                BNode* temp = r->right;
                delete r;
                return temp;
            }
            else if (r->right == NULL) {
                BNode* temp = r->left;
                delete r;
                return temp;
            }
            else {
                BNode* temp = findMin(r->right);

                r->data = temp->data;

                r->right = deleteNode(r->right, temp->data->id, dummy);
            }
        }

        return r;
    }

    // Inorder traversal
    void inorder(BNode* x) {
        if (x != NULL) {
            inorder(x->left);
            showFlight(x->data);
            inorder(x->right);
        }
    }

    void rangeRec(BNode* r, int lo, int hi, int& count) {
        if (r == NULL) {
            return;
        }

        if (lo < r->data->id) {
            rangeRec(r->left, lo, hi, count);
        }

        if (r->data->id >= lo && r->data->id <= hi) {
            showFlight(r->data);
            count++;
        }

        if (hi > r->data->id) {
            rangeRec(r->right, lo, hi, count);
        }
    }

    void countRec(BNode* r, string dest[], int cnt[], int& n) {
        if (r == NULL) {
            return;
        }

        countRec(r->left, dest, cnt, n);

        int k = -1;

        for (int i = 0; i < n; i++) {
            if (dest[i] == r->data->destination) {
                k = i;
                break;
            }
        }

        if (k == -1 && n < 50) {
            dest[n] = r->data->destination;
            cnt[n] = 1;
            n++;
        }
        else if (k != -1) {
            cnt[k]++;
        }

        countRec(r->right, dest, cnt, n);
    }

    int waitingRec(BNode* r, string from, string to) {
        if (r == NULL) {
            return 0;
        }

        int c = waitingRec(r->left, from, to);

        Flight* f = r->data;

        if (f->isWaiting() && f->source == from && f->destination == to) {
            cout << "      flight " << f->id << " ("
                << f->airline << ", " << f->status << ")\n";
            c++;
        }

        return c + waitingRec(r->right, from, to);
    }

    void saveRec(BNode* r, ofstream& out) {
        if (r == NULL) {
            return;
        }

        saveRec(r->left, out);

        Flight* f = r->data;

        out << f->id << "," << f->source << "," << f->destination << ","
            << f->airline << "," << f->departure << "," << f->arrival << ","
            << f->duration << "," << f->price << "," << f->status << ","
            << f->delayMinutes << "," << f->score << endl;

        saveRec(r->right, out);
    }

    void showFlight(Flight* f) {
        cout << f->id << " " << f->source << " -> "
            << f->destination << " " << f->airline << " "
            << f->departure << "-" << f->arrival << " Rs."
            << f->price << " " << f->status
            << " delay:" << f->delayMinutes << endl;
    }

    Flight* search(int id) {
        BNode* r = root;

        while (r != NULL) {
            if (id == r->data->id) {
                return r->data;
            }

            if (id < r->data->id) {
                r = r->left;
            }
            else {
                r = r->right;
            }
        }

        return NULL;
    }

    Flight* remove(int id) {
        Flight* removed = NULL;

        root = deleteNode(root, id, removed);

        return removed;
    }

    void displayAll() {
        if (root == NULL) {
            cout << "No flights.\n";
        }
        else {
            inorder(root);
        }
    }

    void range(int lo, int hi) {
        int count = 0;

        rangeRec(root, lo, hi, count);

        cout << count << " flight(s) with ID "
            << lo << " to " << hi << endl;
    }

    void countPerDestination() {
        string dest[50];
        int cnt[50];
        int n = 0;

        countRec(root, dest, cnt, n);



        for (int i = 0; i < n; i++) {
            cout << dest[i] << " " << cnt[i] << endl;
        }
    }

    int printWaitingOnLeg(string from, string to) {
        return waitingRec(root, from, to);
    }

    void save(ofstream& out) {
        saveRec(root, out);
    }
};

#endif