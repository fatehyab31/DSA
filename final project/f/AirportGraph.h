#ifndef AIRPORTGRAPH_H
#define AIRPORTGRAPH_H

#include <fstream>
#include <iostream>
#include <string>
#include "FlightBST.h"

using namespace std;

struct AdjNode {
    string airport;
    int distance;
    AdjNode* next;
};

enum Color { WHITE, GRAY, BLACK };

class AirportGraph {
private:
    string airports[20];
    AdjNode* adj[20];
    int count;

public:

    AirportGraph() {
        count = 0;

        for (int i = 0; i < 20; i++) {
            adj[i] = NULL;
        }
    }

    int getIndex(string name) {
        for (int i = 0; i < count; i++) {
            if (airports[i] == name) {
                return i;
            }
        }

        return -1;
    }
    bool hasRoute(const string& source, const string& dest) {
        int s = getIndex(source);
        if (s == -1) return false;
        AdjNode* temp = adj[s];
        while (temp != NULL) {
            if (temp->airport == dest) return true;
            temp = temp->next;
        }
        return false;
    }

    void BFS(string source)
    {
        Color color[20];
        int d[20];
        int parent[20];


        for (int i = 0; i < count; i++)
        {
            color[i] = WHITE;
            d[i] = -1;
            parent[i] = -1;
        }

        int s = getIndex(source);

        if (s == -1)
        {
            cout << "Airport not found.\n";
            return;
        }


        color[s] = GRAY;
        d[s] = 0;
        parent[s] = -1;

        int Q[20];
        int front = 0;
        int rear = 0;

        enqueue(Q, rear, s);


        while (front < rear)
        {
            int u = dequeue(Q, front);

            AdjNode* temp = adj[u];

            while (temp != NULL)
            {
                int v = getIndex(temp->airport);

                if (v != -1 && color[v] == WHITE)
                {
                    color[v] = GRAY;
                    d[v] = d[u] + 1;
                    parent[v] = u;

                    enqueue(Q, rear, v);
                }

                temp = temp->next;
            }

            color[u] = BLACK;
        }

        cout << "\nReachable Airports from " << source << ":\n";

        for (int i = 0; i < count; i++)
        {
            if (color[i] != WHITE)
            {
                cout << airports[i] << endl;
            }
        }
    }

    int addAirport(string name) {

        for (int i = 0; i < count; i++) {
            if (airports[i] == name) {
                return i;
            }
        }

        airports[count] = name;
        count++;

        return count - 1;
    }

    void enqueue(int Q[], int& rear, int value) {
        Q[rear] = value;
        rear++;
    }

    int dequeue(int Q[], int& front) {
        int value = Q[front];
        front++;
        return value;
    }


    void loadFromFile() {
        ifstream in("routes.txt");

        if (!in) {
            return;
        }

        string source;
        string destination;
        int distance;

        while (in >> source >> destination >> distance) {
            addRoute(source, destination, distance);
        }
    }

    void saveToFile() {
        ofstream out("routes.txt");

        if (!out) {
            return;
        }

        for (int i = 0; i < count; i++) {
            AdjNode* temp = adj[i];

            while (temp != NULL) {
                int destinationIndex = getIndex(temp->airport);

                if (i < destinationIndex) {
                    out << airports[i] << " "
                        << temp->airport << " "
                        << temp->distance << endl;
                }

                temp = temp->next;
            }
        }
    }
    void addRoute(string a1, string a2, int distance) {

        if (a1 == a2) {
            cout << "Self routes are not allowed!" << endl;
            return;
        }

        int i = addAirport(a1);
        int j = addAirport(a2);

        AdjNode* temp = adj[i];

        while (temp != NULL) {
            if (temp->airport == a2) {
                cout << "Route already exists!" << endl;
                return;
            }

            temp = temp->next;
        }

        AdjNode* newNode = new AdjNode;
        newNode->airport = a2;
        newNode->distance = distance;
        newNode->next = adj[i];
        adj[i] = newNode;

        newNode = new AdjNode;
        newNode->airport = a1;
        newNode->distance = distance;
        newNode->next = adj[j];
        adj[j] = newNode;

        cout << "Route added successfully!" << endl;
    }

   
    void display() {

        if (count == 0) {
            cout << "No airports available." << endl;
            return;
        }

        cout << "\nAirport Network:\n";

        for (int i = 0; i < count; i++) {

            cout << airports[i] << " -> ";

            AdjNode* temp = adj[i];

            while (temp != NULL) {
                cout << temp->airport
                    << " (" << temp->distance << " km) ";

                temp = temp->next;
            }

            cout << endl;
        }
    }

    int getDistance(int u, int v) {

        AdjNode* temp = adj[u];

        while (temp != NULL) {

            if (temp->airport == airports[v]) {
                return temp->distance;
            }

            temp = temp->next;
        }

        return -1;
    }


    void fewestStops(string source, string dest) {

        Color color[20];
        int d[20];
        int parent[20];

        for (int i = 0; i < count; i++) {
            color[i] = WHITE;
            d[i] = -1;
            parent[i] = -1;
        }

        int s = getIndex(source);
        int t = getIndex(dest);

        if (s == -1 || t == -1) {
            cout << "Airport not found.\n";
            return;
        }

        color[s] = GRAY;
        d[s] = 0;
        parent[s] = -1;

        int Q[20];
        int front = 0;
        int rear = 0;

        enqueue(Q, rear, s);

        while (front < rear) {

            int u = dequeue(Q, front);

            AdjNode* temp = adj[u];

            while (temp != NULL) {

                int v = getIndex(temp->airport);

                if (v != -1 && color[v] == WHITE) {

                    color[v] = GRAY;
                    d[v] = d[u] + 1;
                    parent[v] = u;

                    enqueue(Q, rear, v);
                }

                temp = temp->next;
            }

            color[u] = BLACK;
        }

        if (color[t] == WHITE) {
            cout << "No route found.\n";
            return;
        }

        int path[20];
        int len = 0;
        int cur = t;

        while (cur != -1) {
            path[len] = cur;
            len++;
            cur = parent[cur];
        }

        cout << "\nFewest-stops route ("
            << d[t] << " legs):\n";

        int totalKm = 0;

        for (int i = len - 1; i >= 0; i--) {

            cout << airports[path[i]];

            if (i > 0) {
                cout << " -> ";
            }
        }

        cout << endl;

        for (int i = len - 1; i > 0; i--) {

            int km = getDistance(path[i], path[i - 1]);

            totalKm += km;

            cout << airports[path[i]]
                << " -> "
                << airports[path[i - 1]]
                << " : " << km << " km\n";
        }

        cout << "Total distance: "
            << totalKm << " km\n";
    }


    void findAllRoutes(
        int current,
        int destination,
        bool visited[],
        int path[],
        int pathLength,
        int distance,
        int shortestPath[],
        int& shortestLength,
        int& shortestDistance
    ) {

        visited[current] = true;

        path[pathLength] = current;
        pathLength++;


        if (current == destination) {

            cout << "\nRoute: ";

            for (int i = 0; i < pathLength; i++) {

                cout << airports[path[i]];

                if (i != pathLength - 1) {
                    cout << " -> ";
                }
            }

            cout << "\nTotal Distance: "
                << distance << " km" << endl;

            if (distance < shortestDistance) {

                shortestDistance = distance;
                shortestLength = pathLength;

                for (int i = 0; i < pathLength; i++) {
                    shortestPath[i] = path[i];
                }
            }

            visited[current] = false;
            return;
        }

        AdjNode* temp = adj[current];

        while (temp != NULL) {

            int v = getIndex(temp->airport);

            if (v != -1 && visited[v] == false) {

                findAllRoutes(
                    v,
                    destination,
                    visited,
                    path,
                    pathLength,
                    distance + temp->distance,
                    shortestPath,
                    shortestLength,
                    shortestDistance
                );
            }

            temp = temp->next;
        }

        visited[current] = false;
    }


    void allRoutes(string source, string destination) {

        int start = getIndex(source);
        int end = getIndex(destination);

        if (start == -1 || end == -1) {
            cout << "Airport not found!" << endl;
            return;
        }

        bool visited[20] = { false };

        int path[20];
        int shortestPath[20];

        int shortestLength = 0;
        int shortestDistance = 999999;

        cout << "\nAll Possible Routes:\n";

        findAllRoutes(
            start,
            end,
            visited,
            path,
            0,
            0,
            shortestPath,
            shortestLength,
            shortestDistance
        );

        if (shortestDistance == 999999) {
            cout << "\nNo route available!" << endl;
            return;
        }

        cout << "\nShortest Distance Route: ";

        for (int i = 0; i < shortestLength; i++) {

            cout << airports[shortestPath[i]];

            if (i != shortestLength - 1) {
                cout << " -> ";
            }
        }

        cout << "\nShortest Distance: "
            << shortestDistance << " km" << endl;
    }
};


void module3Menu() {

    AirportGraph g;

    g.loadFromFile();

    int choice;

    do {

        cout << "\n===== AIRPORT NETWORK =====\n";
        cout << "1. Add Route\n";
        cout << "2. Display Network\n";
        cout << "3. Reachable Airports\n";
        cout << "4. Fewest Stops Route\n";
        cout << "5. All Possible Routes\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {

            string a1, a2;
            int distance;

            cout << "Enter first airport: ";
            cin >> a1;

            cout << "Enter second airport: ";
            cin >> a2;

            cout << "Enter distance: ";
            cin >> distance;

            g.addRoute(a1, a2, distance);
        }

        else if (choice == 2) {
            g.display();
        }

        else if (choice == 3) {

            string source;

            cout << "Enter source airport: ";
            cin >> source;

            g.BFS(source);
        }

        else if (choice == 4) {

            string source, destination;

            cout << "Enter source airport: ";
            cin >> source;

            cout << "Enter destination airport: ";
            cin >> destination;

            g.fewestStops(source, destination);
        }

        else if (choice == 5) {

            string source, destination;

            cout << "Enter source airport: ";
            cin >> source;

            cout << "Enter destination airport: ";
            cin >> destination;
            g.allRoutes(source, destination);
        }

        else if (choice == 6) {
            g.saveToFile();
            cout << "Routes saved. Exiting Module 3.\n";
        }

        else {
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);
}

#endif