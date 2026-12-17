#ifndef FLIGHTSYSTEM_H
#define FLIGHTSYSTEM_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Flight.h"
#include "FlightBST.h"
#include "RunwayQueue.h"
#include "AirportGraph.h"

using namespace std;

class FlightSystem {
private:
    FlightBST bst;
    RunwayQueue runway;
    AirportGraph graph;

public:

    FlightSystem() {}

    void loadFlights() {
        ifstream in("flights.txt");

        if (!in) {
            cout << "No flights file found.\n";
            return;
        }

        int loaded = 0, waiting = 0, skipped = 0;
        string line;

        while (getline(in, line)) {
            if (line.empty()) {
                continue;
            }

            string t[11];
            stringstream ss(line);
            int k = 0;

            while (k < 11 && getline(ss, t[k], ',')) {
                k++;
            }

            if (k != 11) {
                skipped++;
                continue;
            }

            Flight temp;

            temp.id = stoi(t[0]);
            temp.source = t[1];
            temp.destination = t[2];
            temp.airline = t[3];
            temp.departure = t[4];
            temp.arrival = t[5];
            temp.duration = stof(t[6]);
            temp.price = stoi(t[7]);
            temp.status = t[8];
            temp.delayMinutes = stoi(t[9]);

            if (bst.search(temp.id)) {
                skipped++;
                continue;
            }

            temp.updateScore();

            Flight* f = new Flight(temp);

            bst.insert(f);
            loaded++;

            if (f->isWaiting()) {
                if (runway.insert(f)) {
                    waiting++;
                }
            }
        }

        cout << loaded << " flights loaded, "
            << waiting << " waiting, "
            << skipped << " skipped.\n";
    }

    void addFlight() {
        Flight temp;

        cout << "Flight ID: ";
        cin >> temp.id;

        if (bst.search(temp.id)) {
            cout << "Flight ID already exists.\n";
            return;
        }

        cout << "Source: ";
        cin >> temp.source;

        cout << "Destination: ";
        cin >> temp.destination;

        if (!graph.hasRoute(temp.source, temp.destination)) {
            cout << "No direct route available.\n";
            cout << "Suggested connecting route:\n";
            graph.fewestStops(temp.source, temp.destination);
            return;
        }

        cout << "Airline: ";
        cin >> temp.airline;

        cout << "Departure (HH:MM): ";
        cin >> temp.departure;

        cout << "Arrival (HH:MM): ";
        cin >> temp.arrival;

        cout << "Duration (hours): ";
        cin >> temp.duration;

        cout << "Price: ";
        cin >> temp.price;

        cout << "Delay minutes (0-99): ";
        cin >> temp.delayMinutes;

        if (temp.delayMinutes < 0 || temp.delayMinutes > 99) {
            cout << "Invalid delay minutes.\n";
            return;
        }

        if (temp.delayMinutes > 0) {
            temp.status = "Delayed";
        }
        else {
            temp.status = "Scheduled";
        }

        temp.updateScore();

        Flight* f = new Flight(temp);

        bst.insert(f);
        runway.insert(f);

        cout << "Flight added. Score: " << f->score << endl;
    }

    void searchFlight() {
        int id;

        cout << "Flight ID: ";
        cin >> id;

        Flight* f = bst.search(id);

        if (f != NULL) {
            bst.showFlight(f);
        }
        else {
            cout << "Flight not found.\n";
        }
    }

    void cancelFlight() {
        int id;

        cout << "Flight ID: ";
        cin >> id;

        Flight* f = bst.search(id);

        if (f == NULL) {
            cout << "Flight not found.\n";
            return;
        }

        if (f->isWaiting()) {
            runway.removeFlight(f);
        }

        bst.remove(id);
        delete f;

        cout << "Flight cancelled and removed.\n";
    }

    void clearNext() {
        Flight* f = runway.extractMax();

        if (f == NULL) {
            cout << "No flights to clear.\n";
            return;
        }

        f->status = "Departed";
        f->updateScore();

        cout << "Flight " << f->id
            << " to " << f->destination
            << " cleared for takeoff.\n";
    }

    void declareEmergency() {
        int id;

        cout << "Flight ID: ";
        cin >> id;

        Flight* f = bst.search(id);

        if (f == NULL || !f->isWaiting()) {
            cout << "Flight not found or not waiting.\n";
            return;
        }

        if (f->status == "Emergency") {
            cout << "Already an emergency.\n";
            return;
        }

        f->status = "Emergency";
        f->updateScore();

        runway.update(f);

        cout << "Emergency declared. New score: "
            << f->score << endl;
    }

    void reportDelay() {
        int id, m;

        cout << "Flight ID: ";
        cin >> id;

        cout << "Delay minutes: ";
        cin >> m;

        Flight* f = bst.search(id);

        if (f == NULL || !f->isWaiting()) {
            cout << "Flight not found or not waiting.\n";
            return;
        }

        if (m < 1 || f->delayMinutes + m > 99) {
            cout << "Invalid delay minutes.\n";
            return;
        }

        f->delayMinutes += m;

        if (f->status == "Scheduled") {
            f->status = "Delayed";
        }

        f->updateScore();
        runway.update(f);

        cout << "Delay recorded. New score: "
            << f->score << endl;
    }

    void saveAll() {
        ofstream out("flights.txt");

        bst.save(out);
        out.close();

        graph.saveToFile();

        cout << "Data saved.\n";
    }

    void printMenu() {
        cout << "\n===== FLIGHT MANAGEMENT SYSTEM =====\n";

        cout << "\nFLIGHT RECORDS AND RUNWAY\n";
        cout << "1. Add Flight\n";
        cout << "2. Search Flight\n";
        cout << "3. Cancel Flight\n";
        cout << "4. Display All Flights\n";
        cout << "5. Flights in ID Range\n";
        cout << "6. Count per Destination\n";
        cout << "7. Departure Board\n";
        cout << "8. Clear Next for Takeoff\n";
        cout << "9. Declare Emergency\n";
        cout << "10. Report Delay\n";
        cout << "\nAIRPORT NETWORK\n";
        cout << "11. Add Route\n";
        cout << "12. Display Network\n";
        cout << "13. Reachable\n";
        cout << "14. Fewest-Stops Route\n";
        cout << "15. All Possible Routes (DFS)\n";

        cout << "0. Save and Exit\n";
        cout << "Choice: ";
    }

    void run() {
        graph.loadFromFile();
        loadFlights();

        int choice;

        do {
            printMenu();
            cin >> choice;

            if (choice == 1) {
                addFlight();
            }
            else if (choice == 2) {
                searchFlight();
            }
            else if (choice == 3) {
                cancelFlight();
            }
            else if (choice == 4) {
                bst.displayAll();
            }
            else if (choice == 5) {
                int lo, hi;

                cout << "From ID: ";
                cin >> lo;

                cout << "To ID: ";
                cin >> hi;

                bst.range(lo, hi);
            }
            else if (choice == 6) {
                bst.countPerDestination();
            }
            else if (choice == 7) {
                runway.display();
            }
            else if (choice == 8) {
                clearNext();
            }
            else if (choice == 9) {
                declareEmergency();
            }
            else if (choice == 10) {
                reportDelay();
            }
            else if (choice == 11) {
                string a, b;
                int d;

                cout << "Airport 1: ";
                cin >> a;

                cout << "Airport 2: ";
                cin >> b;

                cout << "Distance km: ";
                cin >> d;

                graph.addRoute(a, b, d);
            }
            else if (choice == 12) {
                graph.display();
            }
            else if (choice == 13) {
                string a;

                cout << "Start airport: ";
                cin >> a;

                graph.BFS(a);
            }
            else if (choice == 14) {
                string a, b;

                cout << "From: ";
                cin >> a;

                cout << "To: ";
                cin >> b;

                graph.fewestStops(a, b);
            }
            else if (choice == 15) {
                string a, b;

                cout << "From: ";
                cin >> a;

                cout << "To: ";
                cin >> b;

                graph.allRoutes(a, b);
            }
            else if (choice == 0) {
                saveAll();
                cout << "Goodbye.\n";
            }
            else {
                cout << "Invalid choice.\n";
            }

        } while (choice != 0);
    }
};

#endif