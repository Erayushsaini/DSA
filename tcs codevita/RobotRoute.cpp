#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

struct Node {
    int time, row, col, battery, parity, mode, key, chargeTime;

    bool operator>(const Node& other) const {
        return time > other.time;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int rows, cols, maxBattery, timeLimit;
    if (!(cin >> rows >> cols >> maxBattery >> timeLimit)) return 0;

    vector<string> maze(rows);
    int startRow = -1, startCol = -1;

    for (int i = 0; i < rows; i++) {
        cin >> maze[i];
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 'S') {
                startRow = i;
                startCol = j;
            }
        }
    }

    if (startRow == -1) return 0;

    int totalStates = rows * cols * (maxBattery + 1) * 2 * 2 * 2 * (timeLimit + 1);
    vector<int> distance(totalStates, 1e9);

    auto stateId = [&](int row, int col, int battery, int parity, int mode, int key, int chargeTime) {
        return (((((row * cols + col) * (maxBattery + 1) + battery) * 2 + parity) * 2 + mode) * 2 + key) * (timeLimit + 1) + chargeTime;
    };

    priority_queue<Node, vector<Node>, greater<Node>> minHeap;

    int startStateId = stateId(startRow, startCol, maxBattery, 0, 0, 0, 0);
    distance[startStateId] = 0;
    minHeap.push({0, startRow, startCol, maxBattery, 0, 0, 0, 0});

    int rowDelta[] = {-1, 1, 0, 0};
    int colDelta[] = {0, 0, -1, 1};

    while (!minHeap.empty()) {
        Node current = minHeap.top();
        minHeap.pop();

        int currentTime = current.time;
        int row = current.row;
        int col = current.col;
        int battery = current.battery;
        int parity = current.parity;
        int mode = current.mode;
        int key = current.key;
        int chargeTime = current.chargeTime;

        if (mode == 1 && maze[row][col] == 'D') {
            cout << currentTime;
            return 0;
        }

        if (currentTime > distance[stateId(row, col, battery, parity, mode, key, chargeTime)]) continue;

        {
            int nextTime = currentTime + 1;
            int nextChargeTime = chargeTime + (mode == 1 ? 1 : 0);

            if (mode == 0 || nextChargeTime <= timeLimit) {
                int nextParity = nextTime % 2;
                int nextStateId = stateId(row, col, battery, nextParity, mode, key, nextChargeTime);

                if (nextTime < distance[nextStateId]) {
                    distance[nextStateId] = nextTime;
                    minHeap.push({nextTime, row, col, battery, nextParity, mode, key, nextChargeTime});
                }
            }
        }

        if (maze[row][col] == 'C') {
            int nextTime = currentTime + 1;
            int nextChargeTime = chargeTime + (mode == 1 ? 1 : 0);

            if (mode == 0 || nextChargeTime <= timeLimit) {
                int nextParity = nextTime % 2;
                int nextBattery = maxBattery;
                int nextStateId = stateId(row, col, nextBattery, nextParity, mode, key, nextChargeTime);

                if (nextTime < distance[nextStateId]) {
                    distance[nextStateId] = nextTime;
                    minHeap.push({nextTime, row, col, nextBattery, nextParity, mode, key, nextChargeTime});
                }
            }
        }

        for (int direction = 0; direction < 4; direction++) {
            int nextRow = row + rowDelta[direction];
            int nextCol = col + colDelta[direction];

            if (nextRow < 0 || nextRow >= rows || nextCol < 0 || nextCol >= cols) continue;

            char cell = maze[nextRow][nextCol];

            if (cell == '#') continue;
            if (cell == 'G' && parity != 0) continue;
            if (cell == 'W' && mode == 1) continue;
            if (cell == 'D' && mode == 1 && key == 0) continue;

            int timeCost = 1;
            int batteryCost = 1;

            if (cell == 'X') {
                timeCost = 2;
                batteryCost = 1;
            }
            else if (cell == 'W') {
                timeCost = 1;
                batteryCost = 2;
            }

            if (battery < batteryCost) continue;

            int nextBattery = battery - batteryCost;
            int nextTime = currentTime + timeCost;
            int nextMode = mode;
            int nextKey = key;
            int nextChargeTime = chargeTime;

            if (cell == 'P' && mode == 0) {
                nextMode = 1;
                nextChargeTime = 0;
            }
            else if (mode == 1 || nextMode == 1) {
                nextChargeTime = chargeTime + timeCost;
            }

            if ((mode == 1 || nextMode == 1) && nextChargeTime > timeLimit) continue;

            if (cell == 'H' && nextMode == 1) {
                nextKey = 1;
            }

            int nextParity = nextTime % 2;
            int nextStateId = stateId(nextRow, nextCol, nextBattery, nextParity, nextMode, nextKey, nextChargeTime);

            if (nextTime < distance[nextStateId]) {
                distance[nextStateId] = nextTime;
                minHeap.push({nextTime, nextRow, nextCol, nextBattery, nextParity, nextMode, nextKey, nextChargeTime});
            }
        }
    }

    cout << -1;
    return 0;
}