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

bool edge(string line) {
    for (char c : line) {
        if (c != '#') return false;
    }

    return true;
}

bool up_ok(vector<string>& reg, int x, int y) {
    if (x - 1 < 0) return false;
    return reg[x - 1][y] != '#';
}

bool down_ok(vector<string>& reg, int x, int y) {
    if (x + 1 >= reg.size()) return false;
    return reg[x + 1][y] != '#';
}

bool left_ok(vector<string>& reg, int x, int y) {
    if (y - 1 < 0) return false;
    return reg[x][y - 1] != '#';
}

bool right_ok(vector<string>& reg, int x, int y) {
    if (y + 1 >= reg[0].length()) return false;
    return reg[x][y + 1] != '#';
}


int bfs(vector<string>& reg, int x, int y) {
    queue<tuple<int, int, int>> q; // x, y, path
    vector<vector<bool>> visited(reg.size(), vector<bool>(reg[0].length(), false));
    q.emplace(x, y, 0);

    while(!q.empty()) {
        auto [cx, cy, traversed] = q.front();
        q.pop();

        if (reg[cx][cy] == 'S') return traversed;

        reg[cx][cy] = 'X';
        visited[cx][cy] = true;

        if (up_ok(reg, cx, cy) && !visited[cx - 1][cy]) q.emplace(cx - 1, cy, traversed + 1);
        if (down_ok(reg, cx, cy) && !visited[cx + 1][cy]) q.emplace(cx + 1, cy, traversed + 1);
        if (left_ok(reg, cx, cy) && !visited[cx][cy - 1]) q.emplace(cx, cy - 1, traversed + 1);
        if (right_ok(reg, cx, cy) && !visited[cx][cy + 1]) q.emplace(cx, cy + 1, traversed + 1);
    }

    return -1;
}

pair<int, int> find_mchine(vector<string>& reg) {
    for (int x = 0; x < reg.size(); x++) {
        for (int y = 0; y < reg[0].length(); y++) {
            if (reg[x][y] == '@') return {x, y};
        }
    }
    return {-1, -1};
}

int main() {
    fstream fin("input.txt");

    vector<vector<string>> regions;
    string line;
    while(fin >> line) {
        vector<string> region;
        region.push_back(move(line));
        fin >> line;

        while (!edge(line)) {
            region.push_back(move(line));
            fin >> line;
        }

        region.push_back(move(line));
        regions.push_back(move(region));
    }

    long product = 1;
    for (auto reg : regions) {
        auto cords = find_mchine(reg);
        int sum = 0;
        while(cords.first != -1) {
            sum += bfs(reg, cords.first, cords.second);
            cords = find_mchine(reg);
        }
        product *= sum;
    }

    cout << product << endl;

    return 0;
}