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

bool blocked(vector<string> &board, int x, int y, int bx, int by) {
    if (bx < 0 || bx >= board[0].length()) return true;
    if (by < 0 || by >= board.size()) return true;
    if (board[bx][by] == '#') return true;

    if (bx + 1 == x) return board[bx][by] == 'L' || board[bx][by] == 'J' || board[bx][by] == '-';
    if (bx - 1 == x) return board[bx][by] == '7' || board[bx][by] == 'F' || board[bx][by] == '-';
    if (by + 1 == y) return board[bx][by] == '7' || board[bx][by] == 'J' || board[bx][by] == '|';
    if (by - 1 == y) return board[bx][by] == 'F' || board[bx][by] == 'L' || board[bx][by] == '|';
    return false;
}

bool connected(vector<string> &board, int x, int y, int bx, int by) {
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

bool expand_board(vector<string> &board) {
    int changed = 1;
    while(changed != 0) {
        changed = 0;
        for(int x = 0; x < board.size(); x++) {
            for(int y = 0; y < board[0].length(); y++) {
                if (board[x][y] != '.') continue;

                int count = 0;
                if (blocked(board, x, y, x + 1, y)) count++;
                if (blocked(board, x, y, x - 1, y)) count++;
                if (blocked(board, x, y, x, y + 1)) count++;
                if (blocked(board, x, y, x, y - 1)) count++;

                if (count > 2) return false;
                if (count != 2) goto con;

                if (blocked(board, x, y, x + 1, y) && blocked(board, x, y, x - 1, y)) board[x][y] = '-';
                if (blocked(board, x, y, x, y + 1) && blocked(board, x, y, x, y - 1)) board[x][y] = '|';
                if (blocked(board, x, y, x - 1, y) && blocked(board, x, y, x, y + 1)) board[x][y] = '7';
                if (blocked(board, x, y, x - 1, y) && blocked(board, x, y, x, y - 1)) board[x][y] = 'F';
                if (blocked(board, x, y, x + 1, y) && blocked(board, x, y, x, y + 1)) board[x][y] = 'J';
                if (blocked(board, x, y, x + 1, y) && blocked(board, x, y, x, y - 1)) board[x][y] = 'L';
                goto end;

                con:;
                count = 0;
                if (connected(board, x, y, x + 1, y)) count++;
                if (connected(board, x, y, x - 1, y)) count++;
                if (connected(board, x, y, x, y + 1)) count++;
                if (connected(board, x, y, x, y - 1)) count++;

                if (count > 2) return false;
                if (count != 2) continue;

                if (connected(board, x, y, x + 1, y) && connected(board, x, y, x - 1, y)) board[x][y] = '|';
                if (connected(board, x, y, x, y + 1) && connected(board, x, y, x, y - 1)) board[x][y] = '-';
                if (connected(board, x, y, x - 1, y) && connected(board, x, y, x, y + 1)) board[x][y] = 'L';
                if (connected(board, x, y, x - 1, y) && connected(board, x, y, x, y - 1)) board[x][y] = 'J';
                if (connected(board, x, y, x + 1, y) && connected(board, x, y, x, y + 1)) board[x][y] = 'F';
                if (connected(board, x, y, x + 1, y) && connected(board, x, y, x, y - 1)) board[x][y] = '7';

                end:;
                changed++;
            }
        }
    }
    return true;
}

bool connected_weak(vector<string> &board, int x, int y, int bx, int by) {
    if (bx < 0 || bx >= board[0].length()) return false;
    if (by < 0 || by >= board.size()) return false;
    if (board[bx][by] == '#') return false;
    if (board[bx][by] == '.') return true;

    if (bx + 1 == x) return board[bx][by] == '7' || board[bx][by] == 'F' || board[bx][by] == '|';
    if (bx - 1 == x) return board[bx][by] == 'J' || board[bx][by] == 'L' || board[bx][by] == '|';
    if (by + 1 == y) return board[bx][by] == 'F' || board[bx][by] == 'L' || board[bx][by] == '-';
    if (by - 1 == y) return board[bx][by] == '7' || board[bx][by] == 'J' || board[bx][by] == '-';
    return false;
}

bool valid(vector<string> &board, int x, int y) {
    switch (board[x][y]) {
        case '.': return true;
        case '#': return true;
        case '|': return connected_weak(board, x, y, x + 1, y) && connected_weak(board, x, y, x - 1, y);
        case '-': return connected_weak(board, x, y, x, y + 1) && connected_weak(board, x, y, x, y - 1);
        case 'F': return connected_weak(board, x, y, x + 1, y) && connected_weak(board, x, y, x, y + 1);
        case '7': return connected_weak(board, x, y, x + 1, y) && connected_weak(board, x, y, x, y - 1);
        case 'L': return connected_weak(board, x, y, x - 1, y) && connected_weak(board, x, y, x, y + 1);
        case 'J': return connected_weak(board, x, y, x - 1, y) && connected_weak(board, x, y, x, y - 1);
        default: return true;
    }
}

bool up(char c) {
    switch (c) {
        case '|': return true;
        case 'L': return true;
        case 'J': return true;
        default: return false;
    }
}

bool down(char c) {
    switch (c) {
        case '|': return true;
        case 'F': return true;
        case '7': return true;
        default: return false;
    }
}

bool left(char c) {
    switch (c) {
        case '-': return true;
        case '7': return true;
        case 'J': return true;
        default: return false;
    }
}

bool right(char c) {
    switch (c) {
        case '-': return true;
        case 'F': return true;
        case 'L': return true;
        default: return false;
    }
}

int cycle_length(vector<string> &board, int sx, int sy) {
    int count = 0;
    int w = board[0].length();
    vector<char> visited(board.size() * w, 0);
    pair<int, int> cords = {sx, sy};
    pair<int, int> bef = {-1, -1};
    char cur = board[sx][sy];
    while(!visited[cords.first * w + cords.second]) {
        visited[cords.first * w + cords.second] = 1;
        count++;

        int nx = cords.first;
        int ny = cords.second + 1;
        if (right(cur) && left(board[nx][ny]) && pair<int, int>{nx, ny} != bef) {
            cur = board[nx][ny];
            bef = cords;
            cords = {nx, ny};
            continue;
        }

        nx = cords.first + 1;
        ny = cords.second;
        if (down(cur) && up(board[nx][ny]) &&  pair<int, int>{nx, ny} != bef) {
            cur = board[nx][ny];
            bef = cords;
            cords = {nx, ny};
            continue;
        }

        nx = cords.first;
        ny = cords.second - 1;
        if (left(cur) && right(board[nx][ny]) &&  pair<int, int>{nx, ny} != bef) {
            cur = board[nx][ny];
            bef = cords;
            cords = {nx, ny};
            continue;
        }

        nx = cords.first - 1;
        ny = cords.second;
        if (up(cur) && down(board[nx][ny]) &&  pair<int, int>{nx, ny} != bef) {
            cur = board[nx][ny];
            bef = cords;
            cords = {nx, ny};
            continue;
        }

        return -1;
    }

    return count;
}

bool has_small_loop(vector<string> &b, int max_cycle) {
    int h = b.size(), w = b[0].length();
    vector<char> vis(h * w, 0);
    for (int sx = 0; sx < h; sx++) {
        for (int sy = 0; sy < w; sy++) {
            char c0 = b[sx][sy];
            if (c0 == '.' || c0 == '#' || vis[sx * w + sy]) continue;
            int x = sx, y = sy, px = -1, py = -1, cnt = 0;
            while (true) {
                vis[x * w + y] = 1;
                cnt++;
                char c = b[x][y];
                int nx = -1, ny = -1;
                if (y + 1 < w && right(c) && left(b[x][y + 1]) && !(x == px && y + 1 == py)) {
                    nx = x;
                    ny = y + 1;
                } else if (x + 1 < h && down(c) && up(b[x + 1][y]) && !(x + 1 == px && y == py)) {
                    nx = x + 1;
                    ny = y;
                } else if (y - 1 >= 0 && left(c) && right(b[x][y - 1]) && !(x == px && y - 1 == py)) {
                    nx = x;
                    ny = y - 1;
                } else if (x - 1 >= 0 && up(c) && down(b[x - 1][y]) && !(x - 1 == px && y == py)) {
                    nx = x - 1;
                    ny = y;
                }

                if (nx == -1) break;
                if (nx == sx && ny == sy) {
                    if (cnt < max_cycle) return true;
                    break;
                }
                if (vis[nx * w + ny]) break;
                
                px = x;
                py = y;
                x = nx;
                y = ny;
            }
        }
    }
    return false;
}

bool validate_b(vector<string> &board) {
    int count = 0;
    for(int x = 0; x < board.size(); x++) {
        for(int y = 0; y < board[0].length(); y++) {
            char c = board[x][y];
            if (c == '#') continue;
            count++;
        }
    }

    return count == cycle_length(board, 0, 0);
}

void fill(vector<string> &board) {
    stack<vector<string>> q;
    int h = board.size();
    int l = board[0].length();
    expand_board(board);
    q.push(board);

    int max_cycle = 0;
    for (int x = 0; x < h; x++) {
        for (int y = 0; y < l; y++) {
            if (board[x][y] == '#') continue;
            max_cycle++;
        }
    }

    while(!q.empty()) {
        vector<string> c_board = move(q.top());
        q.pop();

        for(int x = 0; x < h; x++) {
            for(int y = 0; y < l; y++) {
                if (c_board[x][y] != '.') continue;

                for(char c : {'-', '|', 'F', 'J', '7', 'L'}) {
                    c_board[x][y] = c;
                    if (!valid(c_board, x, y)) continue;
                    if (x - 1 >= 0 && !valid(c_board, x - 1, y)) continue;
                    if (x + 1 < h && !valid(c_board, x + 1, y)) continue;
                    if (y - 1 >= 0 && !valid(c_board, x, y - 1)) continue;
                    if (y + 1 < l && !valid(c_board, x, y + 1)) continue;

                    vector<string> copy = c_board;
                    if (!expand_board(copy)) continue;
                    if (has_small_loop(copy, max_cycle)) continue;
                    int cycle = cycle_length(copy, x, y);
                    if (cycle != -1) {
                        if (cycle == max_cycle) {
                            board = copy;
                            return;
                        }
                        continue;
                    }

                    q.push(move(copy));
                }
                goto next;
            }
        }

        next:;
    }
}

int main() {
    fstream fin("input.txt");

    vector<string> board;
    string line;
    while(fin >> line) {
        board.push_back(move(line));
    }

    fill(board);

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