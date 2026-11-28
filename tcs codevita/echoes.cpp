#include <bits/stdc++.h>
using namespace std;

struct State {
    int position;
    int history;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int rows, cols, delay, maxTurns;
    cin >> rows >> cols >> delay >> maxTurns;

    vector<string> grid(rows, string(cols, '.'));

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            cin >> grid[row][col];
        }
    }

    int startPos = -1, targetPos = -1;

    vector<int> switchIndex(rows * cols, -1);
    vector<int> gateIndex(rows * cols, -1);

    int gatePosition[26];
    fill(gatePosition, gatePosition + 26, -1);

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {

            char cell = grid[row][col];
            int position = row * cols + col;

            if (cell == 'S') {
                startPos = position;
            }
            else if (cell == 'T') {
                targetPos = position;
            }
            else if (cell >= 'a' && cell <= 'z') {
                switchIndex[position] = cell - 'a';
            }
            else if (cell >= 'A' && cell <= 'Z') {
                gateIndex[position] = cell - 'A';
                gatePosition[cell - 'A'] = position;
            }
        }
    }

    const int rowDelta[4] = {-1, 1, 0, 0};
    const int colDelta[4] = {0, 0, -1, 1};

    const int directionDelta[4] = {-cols, cols, -1, 1};

    int powerOfFour[6];
    powerOfFour[0] = 1;

    for (int index = 1; index <= 5; index++) {
        powerOfFour[index] = powerOfFour[index - 1] * 4;
    }

    vector<unsigned char> seen(1 << 22, 0);

    auto encodeState = [&](int position, int history, int turnCount) {
        int encodedKey = position;
        encodedKey |= (history << 8);
        encodedKey |= ((turnCount % 6) << 18);
        encodedKey |= ((turnCount < delay) << 21);
        return encodedKey;
    };

    vector<State> currentStates, nextStates;

    currentStates.push_back({startPos, 0});
    seen[encodeState(startPos, 0, 0)] = 1;

    for (int turn = 0; turn < maxTurns; turn++) {

        nextStates.clear();

        bool trapActive = (turn % 6 >= 2 && turn % 6 <= 4);

        for (const State &currentState : currentStates) {

            int position = currentState.position;
            int history = currentState.history;

            int historyLength = min(turn, delay);
            int switchMask = 0;

            int backPosition = position;
            int remainingHistory = history;

            for (int step = 0; step < historyLength; step++) {

                int switchBit = switchIndex[backPosition];

                if (switchBit != -1) {
                    switchMask ^= (1 << switchBit);
                }

                int previousDirection = remainingHistory % 4;
                remainingHistory /= 4;

                backPosition -= directionDelta[previousDirection];
            }

            int echoPosition;

            if (turn < delay) {
                echoPosition = startPos;
            }
            else {
                echoPosition = backPosition;
            }

            int echoNextPosition = -1;

            if (turn >= delay) {

                int oldestDirection = history / powerOfFour[delay - 1];

                echoNextPosition = echoPosition + directionDelta[oldestDirection];
            }

            for (int direction = 0; direction < 4; direction++) {

                int nextRow = position / cols + rowDelta[direction];
                int nextCol = position % cols + colDelta[direction];

                if (nextRow < 0 || nextRow >= rows ||
                    nextCol < 0 || nextCol >= cols) {
                    continue;
                }

                int nextPosition = nextRow * cols + nextCol;
                char nextCell = grid[nextRow][nextCol];

                if (nextCell == '#') {
                    continue;
                }

                if (nextPosition == echoPosition) {
                    continue;
                }

                if (gateIndex[nextPosition] != -1 &&
                    !(switchMask & (1 << gateIndex[nextPosition]))) {
                    continue;
                }

                if (nextCell == '!' && trapActive) {
                    continue;
                }

                int updatedMask = switchMask;

                int switchBit = switchIndex[nextPosition];

                if (switchBit != -1) {

                    bool wasOpen =
                        (updatedMask & (1 << switchBit)) != 0;

                    updatedMask ^= (1 << switchBit);

                    if (wasOpen &&
                        (gatePosition[switchBit] == nextPosition ||
                         gatePosition[switchBit] == echoPosition)) {
                        continue;
                    }
                }

                if (turn >= delay) {

                    if (echoNextPosition == nextPosition) {
                        continue;
                    }

                    char echoCell = grid[echoNextPosition / cols][echoNextPosition % cols];

                    if (echoCell == '!' && trapActive) {
                        continue;
                    }

                    if (gateIndex[echoNextPosition] != -1 &&
                        !(updatedMask &
                          (1 << gateIndex[echoNextPosition]))) {
                        continue;
                    }

                    int echoSwitchBit = switchIndex[echoNextPosition];

                    if (echoSwitchBit != -1) {

                        bool wasOpen =
                            (updatedMask & (1 << echoSwitchBit)) != 0;

                        updatedMask ^= (1 << echoSwitchBit);

                        if (wasOpen &&
                            (gatePosition[echoSwitchBit] == nextPosition ||
                             gatePosition[echoSwitchBit] == echoNextPosition)) {
                            continue;
                        }
                    }
                }

                if (nextPosition == targetPos) {
                    cout << turn + 1;
                    return 0;
                }

                int nextHistory;

                if (turn < delay) {
                    nextHistory = history * 4 + direction;
                }
                else {
                    nextHistory =
                        (history * 4 + direction) % powerOfFour[delay];
                }

                int nextTurn = turn + 1;

                int stateKey = encodeState(nextPosition, nextHistory, nextTurn);

                if (!seen[stateKey]) {

                    seen[stateKey] = 1;

                    nextStates.push_back({nextPosition, nextHistory});
                }
            }
        }

        currentStates.swap(nextStates);

        if (currentStates.empty()) {
            break;
        }
    }

    cout << -1;

    return 0;
}