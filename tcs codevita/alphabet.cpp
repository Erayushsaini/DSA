#include <bits/stdc++.h>
using namespace std;

const string MIRROR_SELF = "AHIMOTUVWXYovwx";
const string WATER_SELF  = "BCDEHIKOXcox";

vector<vector<char>> grid;

bool isLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

char mirrorChar(char ch) {
    if (MIRROR_SELF.find(ch) != string::npos) return ch;
    switch (ch) {
        case 'b': return 'd';
        case 'd': return 'b';
        case 'p': return 'q';
        case 'q': return 'p';
        default:  return 0;
    }
}

char waterChar(char ch) {
    if (WATER_SELF.find(ch) != string::npos) return ch;
    switch (ch) {
        case 'b': return 'p';
        case 'p': return 'b';
        case 'd': return 'q';
        case 'q': return 'd';
        case 'M': return 'W';
        case 'W': return 'M';
        default:  return 0;
    }
}

void expand(int type) {
    int r = grid.size();
    int c = grid[0].size();

    if (type == 0 || type == 2) {
        vector<vector<char>> ng(r, vector<char>(2 * c, 0));
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                char orig = grid[i][j];
                char refl = (orig == 0) ? 0 : mirrorChar(orig);
                if (type == 0) {
                    ng[i][j] = orig;
                    ng[i][2 * c - 1 - j] = refl;
                } else {
                    ng[i][c - 1 - j] = refl;
                    ng[i][c + j] = orig;
                }
            }
        }
        grid = move(ng);
    } else {
        vector<vector<char>> ng(2 * r, vector<char>(c, 0));
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                char orig = grid[i][j];
                char refl = (orig == 0) ? 0 : waterChar(orig);
                if (type == 1) {
                    ng[i][j] = orig;
                    ng[2 * r - 1 - i][j] = refl;
                } else {
                    ng[r - 1 - i][j] = refl;
                    ng[r + i][j] = orig;
                }
            }
        }
        grid = move(ng);
    }
}

long long modPow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int computeRank(vector<vector<int>>& a) {
    int rows = a.size();
    int cols = a[0].size();
    const long long mod = 1'000'000'007LL;

    vector<vector<long long>> mat;
    if (rows > cols) {
        mat.assign(cols, vector<long long>(rows, 0));
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                mat[j][i] = a[i][j];
        swap(rows, cols);
    } else {
        mat.assign(rows, vector<long long>(cols, 0));
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                mat[i][j] = a[i][j];
    }

    int rank = 0;
    for (int col = 0; col < cols && rank < rows; col++) {
        int pivot = -1;
        for (int i = rank; i < rows; i++) {
            if (mat[i][col] != 0) { pivot = i; break; }
        }
        if (pivot == -1) continue;

        swap(mat[rank], mat[pivot]);

        long long inv = modPow(mat[rank][col], mod - 2, mod);
        auto& pivotRow = mat[rank];

        for (int i = rank + 1; i < rows; i++) {
            if (mat[i][col] == 0) continue;
            long long factor = (mat[i][col] * inv) % mod;
            auto& currRow = mat[i];
            for (int j = col; j < cols; j++) {
                long long val = currRow[j] - (factor * pivotRow[j]) % mod;
                if (val < 0) val += mod;
                currRow[j] = val;
            }
        }
        rank++;
    }
    return rank;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, K;
    if (!(cin >> R >> C)) { cout << -1; return 0; }
    if (R <= 0 || C <= 0) { cout << -1; return 0; }

    grid.assign(R, vector<char>(C, 0));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            string s;
            if (!(cin >> s) || s.size() != 1 || !isLetter(s[0])) {
                cout << -1;
                return 0;
            }
            grid[i][j] = s[0];
        }
    }
    if (!(cin >> K)) { cout << -1; return 0; }
    if (K < 0) { cout << -1; return 0; }

    for (int k = 0; k < K; k++) {
        expand(k % 4);
    }

    int rows = grid.size();
    int cols = grid[0].size();
    vector<vector<int>> binary(rows, vector<int>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            binary[i][j] = (grid[i][j] != 0) ? 0 : 1;

    cout << computeRank(binary);
    return 0;
}