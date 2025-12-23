#include <iostream>
#include <vector>
using namespace std;

enum Color { R, G, B, W, Y, O };

char printColor(Color c) {
    switch (c) {
        case R: return 'R';
        case G: return 'G';
        case B: return 'B';
        case W: return 'W';
        case Y: return 'Y';
        case O: return 'O';
    }
    return '?';
}

class Cube2D {
    int n = 3;
    vector<vector<Color>> cube;
    vector<vector<vector<Color>>> history;

public:
    Cube2D() {
        cube = {
            { R, O, G },
            { B, O, O },
            { W, O, Y }
        };
        saveState();
    }

    void saveState() {
        history.push_back(cube);
    }

    void colUp(int c) {
        Color temp = cube[0][c];
        for (int i = 0; i < n - 1; i++)
            cube[i][c] = cube[i + 1][c];
        cube[n - 1][c] = temp;
        saveState();
    }

    void colDown(int c) {
        Color temp = cube[n - 1][c];
        for (int i = n - 1; i > 0; i--)
            cube[i][c] = cube[i - 1][c];
        cube[0][c] = temp;
        saveState();
    }

    void rowLeft(int r) {
        Color temp = cube[r][0];
        for (int j = 0; j < n - 1; j++)
            cube[r][j] = cube[r][j + 1];
        cube[r][n - 1] = temp;
        saveState();
    }

    void rowRight(int r) {
        Color temp = cube[r][n - 1];
        for (int j = n - 1; j > 0; j--)
            cube[r][j] = cube[r][j - 1];
        cube[r][0] = temp;
        saveState();
    }

    void applyMove(string move) {
        int idx = move[0] - '1';
        char dir = move[1];

        if (dir == 'U') colUp(idx);
        else if (dir == 'D') colDown(idx);
        else if (dir == 'L') rowLeft(idx);
        else if (dir == 'R') rowRight(idx);
    }

    void printState(const vector<vector<Color>>& s) {
        for (auto& row : s) {
            for (auto c : row)
                cout << printColor(c) << " ";
            cout << "\n";
        }
        cout << "\n";
    }

    void printHistory() {
        for (int i = 0; i < history.size(); i++) {
            cout << "S " << i << ":\n";
            printState(history[i]);
        }
    }
};

int main() {
    Cube2D cube;

    vector<string> moves = { "1U", "2D", "3R", "1L" };

    for (string m : moves)
        cube.applyMove(m);

    cube.printHistory();
    return 0;
}
