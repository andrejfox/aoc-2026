#include <climits>
#include <cstddef>
#include <functional>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <set>
#include <cmath>
#include <memory>
#include <tuple>
#include <queue>
#include <algorithm>
#include <stack>

using namespace std;

vector<string> board;

bool blocked(int x, int y, int bx, int by) {
    if (bx < 0 || bx >= board[0].length()) return true;
    if (by < 0 || by >= board.size()) return true;
    if (board[bx][by] == '#') return true;

    if (bx + 1 == x) return board[bx][by] == 'L' || board[bx][by] == 'J' || board[bx][by] == '-';
    if (bx - 1 == x) return board[bx][by] == '7' || board[bx][by] == 'F' || board[bx][by] == '-';
    if (by + 1 == y) return board[bx][by] == '7' || board[bx][by] == 'J' || board[bx][by] == '|';
    if (by - 1 == y) return board[bx][by] == 'F' || board[bx][by] == 'L' || board[bx][by] == '|';
    return true;
}

bool connected(int x, int y, int bx, int by) {
    if (bx < 0 || bx >= board[0].length()) return false;
    if (by < 0 || by >= board.size()) return false;
    if (board[bx][by] == '.' || board[bx][by] == '#') return false;

    if (bx + 1 == x) return board[bx][by] == '7' || board[bx][by] == 'F' || board[bx][by] == '|';
    if (bx - 1 == x) return board[bx][by] == 'J' || board[bx][by] == 'L' || board[bx][by] == '|';
    if (by + 1 == y) return board[bx][by] == 'F' || board[bx][by] == 'L' || board[bx][by] == '-';
    if (by - 1 == y) return board[bx][by] == '7' || board[bx][by] == 'J' || board[bx][by] == '-';
    return false;
}

int indx(char c) {
    switch (c) {
        case '|': return 2;
        case '-': return 3;
        case 'F': return 5;
        case '7': return 7;
        case 'L': return 11;
        case 'J': return 13;
        default: return 0;
    }
}

void expand_board() {
    int changed = 1;
    while(changed != 0) {
        changed = 0;
        for(int x = 0; x < board.size(); x++) {
            for(int y = 0; y < board[0].length(); y++) {
                if (board[x][y] != '.') continue;

                int count = 0;
                if (blocked(x, y, x + 1, y)) count++;
                if (blocked(x, y, x - 1, y)) count++;
                if (blocked(x, y, x, y + 1)) count++;
                if (blocked(x, y, x, y - 1)) count++;

                if (count != 2) goto con;

                if (blocked(x, y, x + 1, y) && blocked(x, y, x - 1, y)) board[x][y] = '-';
                if (blocked(x, y, x, y + 1) && blocked(x, y, x, y - 1)) board[x][y] = '|';
                if (blocked(x, y, x - 1, y) && blocked(x, y, x, y + 1)) board[x][y] = '7';
                if (blocked(x, y, x - 1, y) && blocked(x, y, x, y - 1)) board[x][y] = 'F';
                if (blocked(x, y, x + 1, y) && blocked(x, y, x, y + 1)) board[x][y] = 'J';
                if (blocked(x, y, x + 1, y) && blocked(x, y, x, y - 1)) board[x][y] = 'L';
                goto end;

                con:;
                count = 0;
                if (connected(x, y, x + 1, y)) count++;
                if (connected(x, y, x - 1, y)) count++;
                if (connected(x, y, x, y + 1)) count++;
                if (connected(x, y, x, y - 1)) count++;

                if (count != 2) continue;

                if (connected(x, y, x + 1, y) && connected(x, y, x - 1, y)) board[x][y] = '|';
                if (connected(x, y, x, y + 1) && connected(x, y, x, y - 1)) board[x][y] = '-';
                if (connected(x, y, x - 1, y) && connected(x, y, x, y + 1)) board[x][y] = 'L';
                if (connected(x, y, x - 1, y) && connected(x, y, x, y - 1)) board[x][y] = 'J';
                if (connected(x, y, x + 1, y) && connected(x, y, x, y + 1)) board[x][y] = 'F';
                if (connected(x, y, x + 1, y) && connected(x, y, x, y - 1)) board[x][y] = '7';

                end:;
                changed++;
            }
        }
    }
}

int main() {
    fstream fin("input.txt");

    string line;
    while(fin >> line) {
        board.push_back(move(line));
    }

    expand_board();

    long time = 0;
    for(int x = 0; x < board.size(); x++) {
        for(int y = 0; y < board[0].length(); y++) {
            if (board[x][y] == '.' || board[x][y] == '#') continue;
            time += indx(board[x][y]) * (1 + x + 1000 * y);
        }
    }

    cout << time << endl;

    return 0;
}