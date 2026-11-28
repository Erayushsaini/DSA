#include <iostream>
#include <vector>
#include <string>
#include <tuple>

using namespace std;

bool isPerson(int personRow, int personCol, const vector<string>& diagram) {
    int totalRows = diagram.size();
    int totalCols = diagram[0].size();

    if (personRow + 2 >= totalRows || personCol - 1 < 0 || personCol + 1 >= totalCols) return false;
    if (diagram[personRow][personCol] != 'O') return false;
    if (diagram[personRow][personCol - 1] != '.' || diagram[personRow][personCol + 1] != '.') return false;
    if (diagram[personRow + 1][personCol - 1] != '/' || diagram[personRow + 1][personCol] != '|' || diagram[personRow + 1][personCol + 1] != '\\') return false;
    if (diagram[personRow + 2][personCol - 1] != '/' || diagram[personRow + 2][personCol] != '.' || diagram[personRow + 2][personCol + 1] != '\\') return false;

    return true;
}

bool isInside(int personRow, int personCol, int topRow, int leftCol, int bottomRow, int rightCol) {
    return personRow > topRow && personRow + 2 < bottomRow && personCol - 1 > leftCol && personCol + 1 < rightCol;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int rowCount, colCount;
    if (!(cin >> rowCount >> colCount)) return 0;

    vector<string> diagram(rowCount);
    for (int rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        cin >> diagram[rowIndex];
    }

    vector<vector<int>> horizontalPrefix(rowCount, vector<int>(colCount, 0));
    vector<vector<int>> verticalPrefix(rowCount, vector<int>(colCount, 0));

    for (int rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        for (int colIndex = 0; colIndex < colCount; colIndex++) {
            int horizontalValue = (diagram[rowIndex][colIndex] == '-' || diagram[rowIndex][colIndex] == '+') ? 1 : 0;
            int verticalValue = (diagram[rowIndex][colIndex] == '|' || diagram[rowIndex][colIndex] == '+') ? 1 : 0;

            horizontalPrefix[rowIndex][colIndex] = horizontalValue + (colIndex > 0 ? horizontalPrefix[rowIndex][colIndex - 1] : 0);
            verticalPrefix[rowIndex][colIndex] = verticalValue + (rowIndex > 0 ? verticalPrefix[rowIndex - 1][colIndex] : 0);
        }
    }

    auto check_h = [&](int row, int leftColumn, int rightColumn) {
        int segmentCount = horizontalPrefix[row][rightColumn] - (leftColumn > 0 ? horizontalPrefix[row][leftColumn - 1] : 0);
        return segmentCount == rightColumn - leftColumn + 1;
    };

    auto check_v = [&](int column, int topRow, int bottomRow) {
        int segmentCount = verticalPrefix[bottomRow][column] - (topRow > 0 ? verticalPrefix[topRow - 1][column] : 0);
        return segmentCount == bottomRow - topRow + 1;
    };

    auto isValidHouse = [&](int topRow, int leftColumn, int bottomRow, int rightColumn) {
        return check_h(topRow, leftColumn, rightColumn) && check_h(bottomRow, leftColumn, rightColumn) && check_v(leftColumn, topRow, bottomRow) && check_v(rightColumn, topRow, bottomRow);
    };

    vector<tuple<int, int, int, int>> houseBounds;

    for (int topRow = 0; topRow < rowCount; topRow++) {
        for (int leftColumn = 0; leftColumn < colCount; leftColumn++) {
            if (diagram[topRow][leftColumn] != '+') continue;

            for (int rightColumn = leftColumn + 1; rightColumn < colCount; rightColumn++) {
                if (diagram[topRow][rightColumn] != '+') continue;

                for (int bottomRow = topRow + 1; bottomRow < rowCount; bottomRow++) {
                    if (diagram[bottomRow][leftColumn] != '+') continue;

                    if (diagram[bottomRow][rightColumn] == '+') {
                        if (isValidHouse(topRow, leftColumn, bottomRow, rightColumn)) {
                            houseBounds.push_back({topRow, leftColumn, bottomRow, rightColumn});
                        }
                    }
                }
            }
        }
    }

    int personCount = 0;

    for (int rowIndex = 0; rowIndex < rowCount; rowIndex++) {
        for (int colIndex = 0; colIndex < colCount; colIndex++) {
            if (isPerson(rowIndex, colIndex, diagram)) {
                for (auto& house : houseBounds) {
                    if (isInside(rowIndex, colIndex, get<0>(house), get<1>(house), get<2>(house), get<3>(house))) {
                        personCount++;
                        break;
                    }
                }
            }
        }
    }

    cout << personCount;
    return 0;
}