#ifndef FLIGHT_H
#define FLIGHT_H
#include <string>
using namespace std;

class Flight {
public:
    int id;
    string source, destination, airline, departure, arrival, status;
    float duration;
    int price, delayMinutes, score;

    Flight() { id = 0; price = 0; delayMinutes = 0; score = 0; duration = 0; status = "Scheduled"; }

    bool isWaiting() const {
        return status == "Scheduled" || status == "Delayed" || status == "Emergency";
    }
    void updateScore() {
        if (!isWaiting()) { score = 0; return; }
        int base = 100;
        if (status == "Delayed") base = 200;
        else if (status == "Emergency") base = 300;
        score = base + delayMinutes;
    }

    bool operator>(const Flight& o) const {
        if (score != o.score)
            return score > o.score;

        if (departure != o.departure)
            return departure < o.departure;

        return id < o.id;
    }
};
#endif