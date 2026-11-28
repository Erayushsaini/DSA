#include <bits/stdc++.h>
using namespace std;

struct Vehicle {
    int id, priority, arrival, duration;
    int maxWait, charger, reservation;
    int deadline;
    bool started = false;
    bool left = false;

    Vehicle(int id, char type, int arrival,
            int duration, int maxWait,
            int charger, int reservation) {

        this->id = id;
        this->arrival = arrival;
        this->duration = duration;
        this->maxWait = maxWait;
        this->charger = charger;
        this->reservation = reservation;
        this->deadline = arrival + maxWait;

        switch (type) {
            case 'A': priority = 1; break;
            case 'F': priority = 2; break;
            case 'P': priority = 3; break;
            case 'V': priority = 4; break;
            default: priority = 5;
        }
    }
};

struct Compare {
    bool operator()(const Vehicle* a, const Vehicle* b) const {
        if (a->priority != b->priority)
            return a->priority > b->priority;

        if (a->arrival != b->arrival)
            return a->arrival > b->arrival;

        return a->id > b->id;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, K;
    cin >> M >> K;

    vector<Vehicle> vehicles;
    vector<vector<Vehicle*>> reservations(K + 1);

    vehicles.reserve(M);

    for (int i = 0; i < M; i++) {
        int id, arrival, duration, maxWait, charger, reservation;
        char type;

        cin >> id >> type >> arrival >> duration
            >> maxWait >> charger >> reservation;

        vehicles.emplace_back(
            id, type, arrival, duration,
            maxWait, charger, reservation
        );

        if (charger != -1) {
            reservations[charger].push_back(&vehicles.back());
        }
    }

    for (int i = 1; i <= K; i++) {
        sort(reservations[i].begin(), reservations[i].end(),
             [](Vehicle* a, Vehicle* b) {
                 return a->reservation < b->reservation;
             });
    }

    priority_queue<Vehicle*, vector<Vehicle*>, Compare> waiting;

    vector<int> busyUntil(K + 1, 0);

    int maximumWaitingTime = 0;
    int vehiclesLeft = 0;
    int completed = 0;
    int time = 0;

    while (completed < M) {

        for (int i = 1; i <= K; i++) {
            if (busyUntil[i] == time) {
                busyUntil[i] = 0;
            }
        }

        for (Vehicle& v : vehicles) {
            if (v.charger == -1 && v.arrival == time) {
                waiting.push(&v);
            }
        }

        for (Vehicle& v : vehicles) {
            if (v.charger != -1 &&
                v.reservation == time) {

                v.started = true;

                busyUntil[v.charger] =
                    time + v.duration;

                maximumWaitingTime = max(
                    maximumWaitingTime,
                    time - v.arrival
                );

                completed++;
            }
        }

        for (int c = 1; c <= K; c++) {

            if (busyUntil[c] > time) {
                continue;
            }

            vector<Vehicle*> skipped;
            Vehicle* selected = nullptr;

            while (!waiting.empty()) {

                Vehicle* v = waiting.top();
                waiting.pop();

                if (v->deadline < time) {
                    v->left = true;
                    vehiclesLeft++;
                    completed++;
                    continue;
                }

                int nextReservation = INT_MAX;

                for (Vehicle* r : reservations[c]) {
                    if (!r->started &&
                        r->reservation > time) {

                        nextReservation = r->reservation;
                        break;
                    }
                }

                if (time + v->duration <= nextReservation) {
                    selected = v;
                    break;
                }

                skipped.push_back(v);
            }

            for (Vehicle* v : skipped) {
                waiting.push(v);
            }

            if (selected != nullptr) {

                selected->started = true;

                busyUntil[c] =
                    time + selected->duration;

                maximumWaitingTime = max(
                    maximumWaitingTime,
                    time - selected->arrival
                );

                completed++;
            }
        }

        vector<Vehicle*> remaining;

        while (!waiting.empty()) {

            Vehicle* v = waiting.top();
            waiting.pop();

            if (v->deadline == time) {
                v->left = true;
                vehiclesLeft++;
                completed++;
            } else {
                remaining.push_back(v);
            }
        }

        for (Vehicle* v : remaining) {
            waiting.push(v);
        }

        time++;
    }

    cout << maximumWaitingTime << " " << vehiclesLeft;

    return 0;
}